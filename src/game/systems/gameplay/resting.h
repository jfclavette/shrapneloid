#pragma once

#include "game/aliases.h"
#include "game/engine_definition.h"

namespace game {

// Requests the launch of one resting entity per press, the oldest first.
void launch_from_input(world_view world, resource_container &resources, command_queue &commands);

// Makes what bounces rest on the sticky entities it hits, or stick to their side
// if that's where it hit.
void catch_on_hit(world_view world, resource_container &resources, command_queue &commands);

// Follows the edges of what they rest on when its width changes.
void keep_resting_on_targets(world_view world, resource_container &resources, command_queue &commands);

// Sends off everything with a launch_request, aimed by where it rests.
void launch_resting(world_view world, resource_container &resources, command_queue &commands);

// Moves what's attached to another entity along with it.
void follow_targets(world_view world, resource_container &resources, command_queue &commands);

// Makes sticky entities look like it.
void update_sticky_textures(world_view world, resource_container &resources, command_queue &commands);

} // namespace game
