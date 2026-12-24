#pragma once

#include <chrono>

namespace game::components {

struct launchable {
  float speed = 0.0F; // Pixels per second, when launched.
  std::chrono::steady_clock::time_point caught_at{};
};

} // namespace game::components
