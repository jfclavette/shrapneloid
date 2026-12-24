#include "input.h"

#include "engine/platform.h"

namespace engine::resources {
bool input::is_key_down(KeyboardKey key) { return IsKeyDown(key); }
bool input::is_key_pressed(KeyboardKey key) { return IsKeyPressed(key); }

bool input::is_mouse_button_pressed(MouseButton button) { return IsMouseButtonPressed(button); }

Vector2 input::mouse_position(const configuration &config) { return window_to_game(GetMousePosition(), config); }

Vector2 input::mouse_delta() { return GetMouseDelta(); }

void input::set_cursor_captured(bool is_captured) {
  if (is_captured) {
    DisableCursor();
  } else {
    EnableCursor();
  }
}

bool input::is_window_focused() { return IsWindowFocused(); }
} // namespace engine::resources
