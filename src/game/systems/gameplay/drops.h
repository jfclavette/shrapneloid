#pragma once

#include "game/engine_definition.h"

namespace game {

// Spawns what comes out of everything that has no health left.
void spawn_drops(world_view world, resource_container &resources, command_queue &commands);

// Gives new shrapnel and collectibles their first velocity.
void apply_initial_velocities(world_view world, resource_container &resources, command_queue &commands);

} // namespace game
