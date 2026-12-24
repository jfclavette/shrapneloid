#pragma once

#include <raylib.h>

namespace game::components {

// A constant pull in one direction.
struct gravity {
  Vector2 acceleration{0.0F, 0.0F}; // Pixels per second, per second.
};

} // namespace game::components
