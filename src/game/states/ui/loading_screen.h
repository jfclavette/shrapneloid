#pragma once

#include "game/engine_definition.h"
#include "game/resources/level_data.h"

namespace game::states::ui {

// Shows the name and the description of the level that's about to start.
void spawn_level_introduction(resource_container &resources, command_queue &commands, const gr::level_data &level);

} // namespace game::states::ui
