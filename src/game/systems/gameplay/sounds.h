#pragma once

#include "game/engine_definition.h"

namespace game {

// Plays the sound of each hit, which depends on both materials. It's picked at
// random from a few, so it doesn't get repetitive.
void play_hit_sounds(world_view world, resource_container &resources, command_queue &commands);

} // namespace game
