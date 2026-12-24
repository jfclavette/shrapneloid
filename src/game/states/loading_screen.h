#pragma once

#include "events.h"
#include "game/engine_definition.h"

namespace game::states {
struct loading_screen {
  static constexpr auto name = "loading_screen";

  // Moves on to the campaign's next level, instead of loading the current one.
  bool advance_level = false;

  void enter(world_view world, resource_container &resources, command_queue &commands);
  transition_request update(world_view world, const resource_container &resources, command_queue &commands);
};
} // namespace game::states
