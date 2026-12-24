#pragma once

namespace game::components {

enum class player_stat {
  LIVES,
  SCORE,
  PLAY_TIME,
};

// Text that shows one of the player's current stats.
struct player_stat_label {
  player_stat stat;
};

} // namespace game::components
