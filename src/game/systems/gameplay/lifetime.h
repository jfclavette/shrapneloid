#pragma once

#include "game/engine_definition.h"

namespace game {

// Destroys moving entities that have left through the top or the bottom of the
// playing field.
void destroy_out_of_bounds_entities(world_view world, resource_container &resources, command_queue &commands);

} // namespace game
