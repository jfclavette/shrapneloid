#pragma once

namespace game::resources {

struct player {
  // Including the one being played.
  int lives = 0;
  int score = 0;

  // Over the whole campaign, without the pauses and the time between levels.
  double play_seconds = 0.0;

  // Whether a cheat was used in this campaign, which can't set records then.
  bool has_cheated = false;
};

} // namespace game::resources
