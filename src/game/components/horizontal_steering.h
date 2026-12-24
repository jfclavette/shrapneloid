#pragma once

namespace game::components {

// Moves sideways with momentum: speeds up while steered, and coasts to a stop.
struct horizontal_steering {
  float max_speed = 0.0F;    // Pixels per second.
  float acceleration = 0.0F; // Pixels per second, per second. While steering.
  float deceleration = 0.0F; // Same, while coasting to a stop.
  float direction = 0.0F;    // -1 is left, 0 is none, 1 is right.

  // Pixels per second. Unless it's 0, replaces all of the above: there is no
  // limit to how fast the mouse can move things.
  float mouse_velocity = 0.0F;
};

} // namespace game::components
