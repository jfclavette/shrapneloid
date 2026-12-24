#pragma once

#include <raylib.h>

namespace engine::components {

struct position {
  Vector2 value{0.0F, 0.0F}; // Center of the entity, in pixels.
};

} // namespace engine::components
