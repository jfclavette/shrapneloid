#pragma once

#include "events.h"
#include "game/engine_definition.h"

namespace game::states {
// Shown when the campaign is won or lost, before going back to the main menu.
struct end_screen {
  static constexpr auto name = "end screen";

  const char *message = "";

  // Victories also show the campaign's records, and can beat them.
  bool is_victory = false;

  void enter(world_view world, resource_container &resources, command_queue &commands);
  transition_request update(world_view world, const resource_container &resources, command_queue &commands);
};
} // namespace game::states
