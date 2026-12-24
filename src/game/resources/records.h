#pragma once

namespace game::resources {

// The best results among the campaign's victories, since the game was started.
// We should read and write to disk obviously, but no need to pollute innocent
// hard drives in the current situation.
struct records {
  int high_score = 0;
  int fastest_seconds = 0;
};

// Which records a victory beat.
struct beaten_records {
  bool high_score = false;
  bool fastest_time = false;
};

} // namespace game::resources
