#pragma once

#include <raylib.h>

namespace engine::components {

struct velocity {
  Vector2 value{0.0F, 0.0F}; // Pixels per second.
};

} // namespace engine::components
