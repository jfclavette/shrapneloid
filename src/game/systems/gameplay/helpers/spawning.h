#pragma once

#include <expected>
#include <string>

#include "game/engine_definition.h"

#include "game/aliases.h"

namespace game {

// Spawns the walls, paddles, balls and blocks of a level.
std::expected<void, std::string> spawn_level(const gr::level_data &level, const gr::prefab_registry &registry,
                                             const gr::configuration &config, command_queue &commands);

// Spawns the bottom paddle, and the top one if the level has it, each with a
// ball.
std::expected<void, std::string> spawn_paddles(const gr::level_data &level, const gr::prefab_registry &registry,
                                               const gr::configuration &config, command_queue &commands);

// Destroys everything that was spawned for the current level.
void destroy_level(world_view world, command_queue &commands);

} // namespace game
