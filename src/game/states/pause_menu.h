#pragma once

#include "events.h"
#include "game/engine_definition.h"
#include "game/states/ui/common.h"
#include "gameplay.h"

namespace game::states {
struct pause_menu {
  static constexpr auto name = "pause menu";

  // The paused game, restored as-is on resume so the level isn't respawned.
  gameplay suspended;

  menu options{};

  void enter(world_view world, resource_container &resources, command_queue &commands);
  transition_request update(world_view world, resource_container &resources, command_queue &commands);
};
} // namespace game::states
