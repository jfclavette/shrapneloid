#pragma once

#include "game/engine_definition.h"

namespace game {

// Adds the frame to the campaign's play time.
void track_play_time(world_view world, resource_container &resources, command_queue &commands);

// Lets the player win the level right away, in debug builds.
void cheat_from_input(world_view world, resource_container &resources, command_queue &commands);

// Takes a life when nothing keeps the player in play anymore. Everything with
// falls_on_death does so, and falling collectibles are lost.
void check_death(world_view world, resource_container &resources, command_queue &commands);

} // namespace game
