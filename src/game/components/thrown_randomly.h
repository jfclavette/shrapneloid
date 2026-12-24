#pragma once

namespace game::components {

// Starts out moving in a random direction. Removed once that's done.
struct thrown_randomly {
  int min_speed = 0; // Pixels per second.
  int max_speed = 0;
};

} // namespace game::components
