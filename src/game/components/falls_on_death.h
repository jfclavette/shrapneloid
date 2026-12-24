#pragma once

namespace game::components {

// When a life is lost, hops into the playing field, then falls out of it
// through the nearest edge. The game goes on once everything has fallen.
struct falls_on_death {
  float hop_speed = 0.0F; // Pixels per second.
  float gravity = 0.0F;   // Pixels per second, per second.
};

} // namespace game::components
