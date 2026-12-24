#pragma once

#include <raylib.h>

#include "engine/resources/configuration.h"

namespace engine {

// The window and the audio device, open for as long as this exists. It has to
// outlive all textures, fonts and sounds, which can't be unloaded afterwards.
class platform {
public:
  explicit platform(const resources::configuration &config);
  ~platform();

  platform(const platform &) = delete;
  platform &operator=(const platform &) = delete;
  platform(platform &&) = delete;
  platform &operator=(platform &&) = delete;

  // Whether the player asked to close the window.
  bool should_close() const;

  // What frames are drawn to, before being scaled to the window.
  RenderTexture2D target() const { return target_; }

private:
  RenderTexture2D target_{};
};

// Where the game is drawn in the window: as large as possible while keeping its
// aspect ratio, and centered.
Rectangle find_viewport(const resources::configuration &config);

// Window-space to world space.
Vector2 window_to_game(Vector2 window_position, const resources::configuration &config);

} // namespace engine
