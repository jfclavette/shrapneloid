#include "collisions.h"

#include <cstdint>
#include <raymath.h>

#include "engine/physics.h"
#include "game/collision_layers.h"
#include "game/systems/gameplay/helpers/deflector_aim.h"

namespace game {

// Only handles the deepest contact. A ball in a corner touches two surfaces,
// and bounces off the other one on the next step.
void bounce_off_surfaces(world_view world, resource_container &resources, command_queue & /*commands*/) {
  auto &hits = resources.get<gr::hits>();

  auto view = world.query<gc::bounces, ec::position, ec::velocity, ec::collider>();
  for (auto [e, bounces, position, velocity, collider] : view) {
    if (world.has<gc::attached_to>(e)) {
      continue;
    }

    // Those entities aim what hits them instead, see bounce_off_deflectors().
    const uint32_t surfaces = bounces.layers & ~collision_layers::deflectors;

    const auto contact = engine::find_deepest_contact(world, e, position.value, collider, surfaces);
    if (!contact) {
      continue;
    }

    const auto &overlap = contact->overlap;
    position.value += overlap.normal * overlap.penetration;

    if (engine::bounce(velocity.value, overlap.normal)) {
      hits.push_back({.mover = e,
                      .target = contact->other,
                      .offset = position.value - world.get<ec::position>(contact->other).value});
    }
  }
}

// Includes contacts on the side. Those that are already leaving pass through.
void bounce_off_deflectors(world_view world, resource_container &resources, command_queue & /*commands*/) {
  auto &hits = resources.get<gr::hits>();
  auto movers = world.query<gc::bounces, ec::position, ec::velocity, ec::collider>();
  auto deflectors = world.query<gc::horizontal_deflector, ec::position, ec::collider>();

  for (auto [mover, bounces, position, velocity, collider] : movers) {
    if (world.has<gc::attached_to>(mover)) {
      continue;
    }

    for (auto [target, deflector, target_position, target_collider] : deflectors) {
      if ((target_collider.layer & bounces.layers) == 0) {
        continue;
      }

      const Vector2 offset = position.value - target_position.value;
      const bool is_approaching = velocity.value.y * deflector.facing < 0.0F;
      if (!is_approaching) {
        continue;
      }

      if (!engine::check_collision(position.value, collider, target_position.value, target_collider)) {
        continue;
      }

      const float speed = Vector2Length(velocity.value);
      velocity.value =
          aim_from_deflector(offset.x, target_collider.half_extents.x, deflector.facing, deflector.max_angle, speed);
      hits.push_back({.mover = mover, .target = target, .offset = offset});
      break;
    }
  }
}

void detect_collected(world_view world, resource_container &resources, command_queue & /*commands*/) {
  auto &hits = resources.get<gr::hits>();
  auto collectibles = world.query<gc::collectible, ec::position, ec::collider>();
  auto collectors = world.query<gc::collector, ec::position, ec::collider>();

  for (auto [mover, collectible, position, collider] : collectibles) {
    for (auto [target, collector, target_position, target_collider] : collectors) {
      if (engine::check_collision(position.value, collider, target_position.value, target_collider)) {
        hits.push_back({.mover = mover, .target = target, .offset = position.value - target_position.value});
        break; // Only one of them gets it.
      }
    }
  }
}

} // namespace game
