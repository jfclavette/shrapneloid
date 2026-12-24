#pragma once

#include "game/engine_definition.h"

namespace game {

// Takes health from what was hit by something that deals damage.
void damage_on_hit(world_view world, resource_container &resources, command_queue &commands);

// Makes sprites match the health that's left.
void update_damage_textures(world_view world, resource_container &resources, command_queue &commands);

// Destroys everything that has no health left. Systems that react to that have
// to run before this, and after the damage.
void destroy_broken_entities(world_view world, resource_container &resources, command_queue &commands);

} // namespace game
