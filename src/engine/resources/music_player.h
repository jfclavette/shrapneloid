#pragma once

#include <optional>

#include "assets.h"
#include "assets/music.h"

namespace engine::resources {

// What should be playing. It's up to update_music() to make it happen.
struct music_player {
  std::optional<asset_key<music>> requested;
  float volume = 1.0F; // From 0 to 1.
  bool is_paused = false;

  std::optional<asset_key<music>> current; // Only changed by update_music().
};

} // namespace engine::resources
