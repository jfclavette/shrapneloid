#pragma once

#include "game/engine_definition.h"

namespace game {

// Steers what the player controls.
void steer_from_input(world_view world, resource_container &resources, command_queue &commands);

// Splits the frame into steps that are short enough for collisions.
void split_frame_into_steps(world_view world, resource_container &resources, command_queue &commands);

// Keeps things from flying too close to horizontal. That only happens to balls
// that were just split: paddles never aim that flat.
void nudge_from_horizontal(world_view world, resource_container &resources, command_queue &commands);

// Advances everything that moves by one step.
void move_entities(world_view world, resource_container &resources, command_queue &commands);

} // namespace game
