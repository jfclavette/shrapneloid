#pragma once

#include <raylib.h>

#include "configuration.h"

namespace engine::resources {
struct input {
  static bool is_key_down(KeyboardKey key);
  static bool is_key_pressed(KeyboardKey key);
  static bool is_mouse_button_pressed(MouseButton button);

  // Returns the mouse position in game space.
  static Vector2 mouse_position(const configuration &config);

  // How far the mouse moved since the last frame, in pixels.
  static Vector2 mouse_delta();

  // While captured, the cursor is hidden and can't leave the window.
  static void set_cursor_captured(bool is_captured);

  // Whether the window is the one that receives the player's input.
  static bool is_window_focused();
};
} // namespace engine::resources
