#pragma once

namespace game::components {

// Starts out moving straight up or down, toward the nearest collector.
struct sent_to_nearest_collector {
  float speed = 0.0F; // Pixels per second.
};

} // namespace game::components
