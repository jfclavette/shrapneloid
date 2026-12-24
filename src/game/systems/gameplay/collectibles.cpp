#include "collectibles.h"

#include <algorithm>
#include <raymath.h>

#include "engine/random.h"

namespace game {

namespace {
constexpr float max_launch_spread = 10.0F * DEG2RAD; // Either way, when launching several at once.

// Calls apply(hit, component) for everything collected this frame that has this
// component.
template <typename Component, typename Apply>
void for_each_collected(world_view world, const resource_container &resources, Apply apply) {
  for (const auto &hit : resources.get<gr::hits>()) {
    if (!world.has<gc::collectible>(hit.mover) || !world.has<gc::collector>(hit.target)) {
      continue;
    }
    if (const auto *component = world.try_get<Component>(hit.mover)) {
      apply(hit, *component);
    }
  }
}

// Slows down everything that has a target speed, but not below min_speed. It
// gets back to its target speed over time. What's resting launches slower.
void slow_down(world_view world, float factor, float min_speed) {
  auto view = world.query<gc::target_speed, ec::velocity>();
  for (auto [e, target, velocity] : view) {
    const float current_speed = Vector2Length(velocity.value);
    const float slow_speed = std::max(current_speed * factor, min_speed);
    velocity.value = Vector2Normalize(velocity.value) * slow_speed;
  }

  // What's resting isn't moving, so slow down its launch instead.
  for (auto [e, launchable] : world.query<gc::launchable>()) {
    launchable.speed = std::max(launchable.speed * factor, min_speed);
  }
}

// In slightly different directions, because those that rest at the same place
// would stay together forever otherwise.
void launch_all_from(world_view world, engine::entity target, command_queue &commands) {
  for (auto [e, attached, launchable] : world.query<gc::attached_to, gc::launchable>()) {
    if (attached.target == target) {
      const float angle_offset = engine::random_float(-max_launch_spread, max_launch_spread);
      commands.add_component(e, gc::launch_request{.angle_offset = angle_offset});
    }
  }
}

// Makes a three-sliced sprite wider or narrower, along with its collider if it
// has one. Does nothing to entities that aren't resizable.
void resize_width(world_view world, engine::entity entity, float width_change) {
  const auto *resizable = world.try_get<gc::horizontally_resizable>(entity);
  auto *sprite = world.try_get<ec::horizontal_three_sliced_sprite>(entity);
  if (resizable == nullptr || sprite == nullptr) {
    return;
  }

  sprite->width = std::clamp(sprite->width + width_change, resizable->min_width, resizable->max_width);

  if (auto *collider = world.try_get<ec::collider>(entity)) {
    collider->half_extents.x = sprite->width * 0.5F;
  }
}

// Adds copies of everything that's splittable, at the same place. They leave at
// the same speed, alternating between each side of the original, turned by a
// random angle in radians. Copies of what's resting are resting too.
void split_entities(world_view world, int copy_count, float min_angle, float max_angle, command_queue &commands) {
  auto view = world.query<gc::splittable, ec::velocity>();
  for (auto [e, splittable, velocity] : view) {
    for (int i = 0; i < copy_count; ++i) {
      const auto copy = commands.spawn_entity(world.copy_components(e));
      const float side = i % 2 == 0 ? -1.0F : 1.0F;
      const float angle = side * engine::random_float(min_angle, max_angle);
      commands.add_component(copy, ec::velocity{.value = Vector2Rotate(velocity.value, angle)});
      // Copies would leave in the same direction as the original, and overlap it.
      commands.remove_component<gc::launch_request>(copy);
    }
  }
}
} // namespace

void apply_added_lives(world_view world, resource_container &resources, command_queue & /*commands*/) {
  auto &player = resources.get<gr::player>();
  for_each_collected<gc::adds_lives>(
      world, resources, [&](const gr::hit & /*hit*/, const gc::adds_lives &effect) { player.lives += effect.count; });
}

void apply_resizing(world_view world, resource_container &resources, command_queue & /*commands*/) {
  for_each_collected<gc::resizes_collector>(world, resources,
                                            [&](const gr::hit &hit, const gc::resizes_collector &effect) {
                                              resize_width(world, hit.target, effect.width_change);
                                            });
}

void apply_stickiness(world_view world, resource_container &resources, command_queue &commands) {
  for_each_collected<gc::changes_collector_stickiness>(
      world, resources, [&](const gr::hit &hit, const gc::changes_collector_stickiness &effect) {
        if (effect.is_sticky) {
          commands.add_component(hit.target, gc::sticky{});
        } else if (world.has<gc::sticky>(hit.target)) {
          commands.remove_component<gc::sticky>(hit.target);
          launch_all_from(world, hit.target, commands);
        }
      });
}

void apply_slowing(world_view world, resource_container &resources, command_queue & /*commands*/) {
  for_each_collected<gc::slows_down>(world, resources, [&](const gr::hit & /*hit*/, const gc::slows_down &effect) {
    slow_down(world, effect.factor, effect.min_speed);
  });
}

void apply_splitting(world_view world, resource_container &resources, command_queue &commands) {
  // The copies only exist after this frame, so splitting once per collectible
  // would leave them out when several are collected together.
  int total_count = 1;
  float min_angle = 0.0F;
  float max_angle = 0.0F;
  for_each_collected<gc::splits>(world, resources, [&](const gr::hit & /*hit*/, const gc::splits &effect) {
    total_count *= 1 + effect.copy_count;
    min_angle = std::max(min_angle, effect.min_angle);
    max_angle = std::max(max_angle, effect.max_angle);
  });

  split_entities(world, total_count - 1, min_angle, max_angle, commands);
}

void score_collected(world_view world, resource_container &resources, command_queue & /*commands*/) {
  auto &player = resources.get<gr::player>();
  for_each_collected<gc::score_value>(
      world, resources, [&](const gr::hit & /*hit*/, const gc::score_value &score) { player.score += score.points; });
}

void destroy_collected(world_view world, resource_container &resources, command_queue &commands) {
  for_each_collected<gc::collectible>(
      world, resources,
      [&](const gr::hit &hit, const gc::collectible & /*collectible*/) { commands.destroy_entity(hit.mover); });
}

} // namespace game
