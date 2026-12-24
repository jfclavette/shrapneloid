#pragma once

#include "game/engine_definition.h"

namespace game {

// Each of these applies one kind of effect from what was collected.
void apply_added_lives(world_view world, resource_container &resources, command_queue &commands);
void apply_resizing(world_view world, resource_container &resources, command_queue &commands);
void apply_stickiness(world_view world, resource_container &resources, command_queue &commands);
void apply_slowing(world_view world, resource_container &resources, command_queue &commands);

// Has to run after apply_slowing(), so that the copies are slowed down too.
void apply_splitting(world_view world, resource_container &resources, command_queue &commands);

// Adds the points of what was collected.
void score_collected(world_view world, resource_container &resources, command_queue &commands);

// Removes what was collected, at the end of the frame. Other systems can still
// react to it until then.
void destroy_collected(world_view world, resource_container &resources, command_queue &commands);

} // namespace game
