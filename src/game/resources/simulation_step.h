#pragma once

namespace game::resources {

// Each frame is simulated in several shorter steps, all of the same length.
// This really should be handled with proper engine physics.
struct simulation_step {
  int count_per_frame = 1;
  float seconds = 0.0F;
};

} // namespace game::resources
