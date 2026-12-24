#pragma once

#include "events.h"
#include "game/engine_definition.h"
#include "game/states/ui/common.h"

namespace game::states {
struct main_menu {
  static constexpr auto name = "main menu";

  void enter(world_view world, resource_container &resources, command_queue &commands);
  transition_request update(world_view world, resource_container &resources, command_queue &commands);
  void exit(world_view world, resource_container &resources, command_queue &commands);

private:
  menu menu_;
};
} // namespace game::states
