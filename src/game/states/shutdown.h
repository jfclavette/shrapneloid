#pragma once

#include "game/engine_definition.h"

namespace game::states {
struct shutdown {
  static constexpr auto name = "shutdown";

  void enter(world_view /*world*/, const resource_container & /*resources*/, command_queue &commands) {
    commands.request_exit();
  }
};
} // namespace game::states
