#pragma once

#include <cstdint>
#include <optional>
#include <raylib.h>

#include "engine/components/collider.h"
#include "engine/entity.h"
#include "engine/views.h"

namespace engine {

struct collision_overlap {
  Vector2 normal{0.0, 0.0}; // Points B -> A (direction to push A out of B)
  float penetration{0.0};
};

struct contact {
  entity other;
  collision_overlap overlap; // The normal points away from other.
};

// Moves everything that has a velocity.
void apply_velocities(world_view world, float delta_seconds);

// How two colliders overlap, if they do. The normal is always horizontal or
// vertical: it's the shortest way out.
std::optional<collision_overlap> check_collision(Vector2 pos_a, const components::collider &col_a, Vector2 pos_b,
                                                 const components::collider &col_b);

// The other collider on one of the layers that the mover's collider overlaps
// the most, if any. Resolving the deepest contact first keeps a ball that rolls
// over the seam between two blocks from catching on the hidden corner.
std::optional<contact> find_deepest_contact(world_view world, entity mover, Vector2 position,
                                            const components::collider &moving_collider, uint32_t layers);

// Mirrors a velocity on a surface. Returns false and leaves velocity unchanged
// when it's already moving away from the surface.
bool bounce(Vector2 &velocity, Vector2 normal);

} // namespace engine
