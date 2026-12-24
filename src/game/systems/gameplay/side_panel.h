#pragma once

#include "game/engine_definition.h"

namespace game {

// Shows the player's current lives, score and time.
void update_side_panel(world_view world, resource_container &resources, command_queue &commands);

} // namespace game
