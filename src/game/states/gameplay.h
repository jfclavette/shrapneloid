#pragma once

#include "events.h"
#include "game/engine_definition.h"

namespace game::states {
class gameplay {
public:
  static constexpr auto name = "gameplay";

  void enter(world_view world, resource_container &resources, command_queue &commands);
  transition_request update(world_view world, resource_container &resources, command_queue &commands);
  void exit(world_view world, resource_container &resources, command_queue &commands);

private:
  // Returns whether the level could be created.
  bool create_level(resource_container &resources, command_queue &commands);

  bool level_created_ = false;
};
} // namespace game::states
