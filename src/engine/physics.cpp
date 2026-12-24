#include "physics.h"

#include <cmath>
#include <raymath.h>

#include "engine/components/position.h"
#include "engine/components/velocity.h"

namespace engine {

void apply_velocities(world_view world, float delta_seconds) {
  auto view = world.query<components::position, components::velocity>();
  for (auto [e, position, velocity] : view) {
    position.value += velocity.value * delta_seconds;
  }
}

// Everything's an AABB. No rotation in this engine.
std::optional<collision_overlap> check_collision(Vector2 pos_a, const components::collider &col_a, Vector2 pos_b,
                                                 const components::collider &col_b) {
  const float dx = pos_a.x - pos_b.x;
  const float dy = pos_a.y - pos_b.y;

  const float overlap_x = col_a.half_extents.x + col_b.half_extents.x - std::abs(dx);
  if (overlap_x <= 0.0F)
    return std::nullopt;

  const float overlap_y = col_a.half_extents.y + col_b.half_extents.y - std::abs(dy);
  if (overlap_y <= 0.0F)
    return std::nullopt;

  if (overlap_x < overlap_y) {
    return collision_overlap{.normal = {dx < 0.0F ? -1.0F : 1.0F, 0.0F}, .penetration = overlap_x};
  }
  return collision_overlap{.normal = {0.0F, dy < 0.0F ? -1.0F : 1.0F}, .penetration = overlap_y};
}

std::optional<contact> find_deepest_contact(world_view world, entity mover, Vector2 position,
                                            const components::collider &moving_collider, uint32_t layers) {
  std::optional<contact> deepest;

  auto view = world.query<components::position, components::collider>();
  for (auto [e, other_position, col] : view) {
    if (e == mover || (col.layer & layers) == 0) {
      continue;
    }

    const auto overlap = check_collision(position, moving_collider, other_position.value, col);
    if (overlap && (!deepest || overlap->penetration > deepest->overlap.penetration)) {
      deepest = contact{.other = e, .overlap = *overlap};
    }
  }

  return deepest;
}

bool bounce(Vector2 &velocity, Vector2 normal) {
  const float into_surface = Vector2DotProduct(velocity, normal);
  if (into_surface >= 0.0F) {
    return false;
  }

  velocity -= normal * (2.0F * into_surface);
  return true;
}

} // namespace engine
