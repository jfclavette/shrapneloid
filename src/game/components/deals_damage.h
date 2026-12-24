#pragma once

namespace game::components {

// Removes health from what it collides with.
struct deals_damage {
  int amount = 1;
};

} // namespace game::components
