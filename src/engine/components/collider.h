#pragma once

#include <cstdint>
#include <raylib.h>

namespace engine::components {

// An AABB, centered on the entity.
struct collider {
  Vector2 half_extents{0.0F, 0.0F};
  // What kind of thing it is, as a single bit. What each one means is up to the
  // game. Nothing bounces off it by default.
  uint32_t layer = 0;
};

} // namespace engine::components
