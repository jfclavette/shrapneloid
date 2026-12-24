#include "resting.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <raymath.h>

#include "game/actions.h"
#include "game/systems/gameplay/helpers/deflector_aim.h"

namespace game {

namespace {
// What has been resting the longest. Entities that spawned together are tied,
// so the lowest one on the screen goes first.
engine::entity find_oldest_resting(world_view world) {
  engine::entity oldest = engine::null_entity;
  std::chrono::steady_clock::time_point oldest_caught_at;
  float oldest_y = 0.0F;

  auto view = world.query<gc::attached_to, gc::launchable, ec::position>();
  for (auto [e, attached, launchable, position] : view) {
    const bool is_older = launchable.caught_at < oldest_caught_at;
    const bool is_tied = launchable.caught_at == oldest_caught_at;
    const bool is_lower = position.value.y > oldest_y;

    if (oldest == engine::null_entity || is_older || (is_tied && is_lower)) {
      oldest = e;
      oldest_caught_at = launchable.caught_at;
      oldest_y = position.value.y;
    }
  }

  return oldest;
}

// Whether something that rests at this offset from the target is beside it, not
// on top.
bool is_on_side(Vector2 offset, const ec::collider &target_collider, const ec::collider &resting_collider) {
  return std::abs(offset.y) < target_collider.half_extents.y + resting_collider.half_extents.y;
}

// The closest horizontal offset that touches the target's side if it's beside it,
// or that keeps all of it on top otherwise.
float fit_to_target(Vector2 offset, const ec::collider &target_collider, const ec::collider &resting_collider) {
  if (is_on_side(offset, target_collider, resting_collider)) {
    return std::copysign(target_collider.half_extents.x + resting_collider.half_extents.x, offset.x);
  }

  const float max_offset = std::max(0.0F, target_collider.half_extents.x - resting_collider.half_extents.x);
  return std::clamp(offset.x, -max_offset, max_offset);
}

} // namespace

void launch_from_input(world_view world, resource_container &resources, command_queue &commands) {
  if (!is_action_pressed(resources, actions::LAUNCH) && !is_mouse_clicked(resources)) {
    return;
  }

  const engine::entity resting_entity = find_oldest_resting(world);
  if (resting_entity == engine::null_entity) {
    return;
  }

  commands.add_component(resting_entity, gc::launch_request{});
}

void catch_on_hit(world_view world, resource_container &resources, command_queue &commands) {
  const auto &hits = resources.get<gr::hits>();
  for (const auto &hit : hits) {
    if (!world.has<gc::bounces>(hit.mover) || !world.has<gc::sticky>(hit.target)) {
      continue;
    }
    if (world.has<gc::collectible>(hit.mover)) {
      continue; // Shrapnel is collected, not caught.
    }

    auto *position = world.try_get<ec::position>(hit.mover);
    auto *velocity = world.try_get<ec::velocity>(hit.mover);
    const auto *collider = world.try_get<ec::collider>(hit.mover);
    const auto *deflector = world.try_get<gc::horizontal_deflector>(hit.target);
    const auto *target_position = world.try_get<ec::position>(hit.target);
    const auto *target_collider = world.try_get<ec::collider>(hit.target);
    if (position == nullptr || velocity == nullptr || collider == nullptr || deflector == nullptr ||
        target_position == nullptr || target_collider == nullptr) {
      continue;
    }

    const float speed = Vector2Length(velocity->value);
    if (speed <= 0.0F) {
      continue; // Already caught by an earlier hit.
    }

    // It only goes on top when its center is above the target. Otherwise it stays
    // on the side at the height where it hit, or level with the corner.
    const Vector2 target_size = target_collider->half_extents;
    const bool is_above = hit.offset.y * deflector->facing >= target_size.y && std::abs(hit.offset.x) <= target_size.x;
    Vector2 offset = is_above ? Vector2{hit.offset.x, deflector->facing * (target_size.y + collider->half_extents.y)}
                              : Vector2{hit.offset.x, std::clamp(hit.offset.y, -target_size.y, target_size.y)};
    offset.x = fit_to_target(offset, *target_collider, *collider);

    velocity->value = {0.0F, 0.0F};
    position->value = target_position->value + offset;
    commands.add_component(hit.mover, gc::attached_to{.target = hit.target, .offset = offset});
    commands.add_component(hit.mover, gc::launchable{.speed = speed, .caught_at = std::chrono::steady_clock::now()});
  }
}

void keep_resting_on_targets(world_view world, resource_container & /*resources*/, command_queue & /*commands*/) {
  auto view = world.query<gc::attached_to, gc::launchable, ec::collider>();
  for (auto [e, attached, launchable, collider] : view) {
    const auto *target_collider = world.try_get<ec::collider>(attached.target);
    if (target_collider == nullptr) {
      continue;
    }

    attached.offset.x = fit_to_target(attached.offset, *target_collider, collider);
  }
}

void launch_resting(world_view world, resource_container & /*resources*/, command_queue &commands) {
  auto view = world.query<gc::launch_request, gc::attached_to, gc::launchable, ec::velocity>();
  for (auto [e, request, attached, launchable, velocity] : view) {
    const auto *deflector = world.try_get<gc::horizontal_deflector>(attached.target);
    const auto *collider = world.try_get<ec::collider>(attached.target);
    if (deflector == nullptr || collider == nullptr) {
      continue;
    }

    const Vector2 aimed = aim_from_deflector(attached.offset.x, collider->half_extents.x, deflector->facing,
                                             deflector->max_angle, launchable.speed);
    velocity.value = Vector2Rotate(aimed, request.angle_offset);
    commands.remove_component<gc::launch_request>(e);
    commands.remove_component<gc::attached_to>(e);
    commands.remove_component<gc::launchable>(e);
  }
}

void follow_targets(world_view world, resource_container & /*resources*/, command_queue & /*commands*/) {
  auto view = world.query<gc::attached_to, ec::position>();
  for (auto [e, attached, position] : view) {
    const auto *target = world.try_get<ec::position>(attached.target);
    if (target == nullptr) {
      continue;
    }

    position.value = target->value + attached.offset;
  }
}

void update_sticky_textures(world_view world, resource_container & /*resources*/, command_queue & /*commands*/) {
  auto view = world.query<gc::sticky_textures, ec::horizontal_three_sliced_sprite>();
  for (auto [e, textures, sprite] : view) {
    const auto &look = world.has<gc::sticky>(e) ? textures.sticky : textures.normal;
    sprite.left = look.left;
    sprite.center = look.center;
    sprite.right = look.right;
  }
}

} // namespace game
