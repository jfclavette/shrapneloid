#pragma once

#include "engine_definition.h"

namespace game {
// Cheats should only work in debug builds, but they're left on for convenience.
// #ifdef NDEBUG
// inline constexpr bool cheats_enabled = false;
// #else
inline constexpr bool cheats_enabled = true;
// #endif

enum class actions {
  CONFIRM,
  PAUSE,
  SKIP,
  LAUNCH,
  UP,
  DOWN,
  LEFT,
  RIGHT,
  CHEAT_WIN_LEVEL,
  COUNT,
};

// Whether the key bound to the action was pressed this frame.
bool is_action_pressed(const resource_container &resources, actions action);

// Whether the key bound to the action is currently held.
bool is_action_down(const resource_container &resources, actions action);

// Whether the left mouse button was pressed this frame.
bool is_mouse_clicked(const resource_container &resources);
} // namespace game
