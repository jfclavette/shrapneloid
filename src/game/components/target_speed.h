#pragma once

namespace game::components {

// While moving, speeds up or slows down until it reaches this speed. Doesn't
// change direction.
struct target_speed {
  float value = 0.0F;        // Pixels per second.
  float acceleration = 0.0F; // Pixels per second, per second.
};

} // namespace game::components
