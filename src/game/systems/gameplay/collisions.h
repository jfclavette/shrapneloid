#pragma once

#include "game/engine_definition.h"

namespace game {

// These change how things move, and record what was hit.

// Bounce balls off walls and blocks.
void bounce_off_surfaces(world_view world, resource_container &resources, command_queue &commands);

// Sends off what bounces on a deflector, aimed by where it hit.
void bounce_off_deflectors(world_view world, resource_container &resources, command_queue &commands);

// Records the collectibles that touch a collector.
void detect_collected(world_view world, resource_container &resources, command_queue &commands);

} // namespace game
