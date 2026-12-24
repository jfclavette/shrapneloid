#pragma once

#include "game/engine_definition.h"

namespace game::states::ui {

// Spawns the images behind the playing field and the side panel. They're
// destroyed with the level.
void spawn_backgrounds(resource_container &resources, command_queue &commands);

// Spawns the labels to the right of the playing field: the current game, and
// the records to beat if there are any. They're destroyed with the level.
void spawn_side_panel(resource_container &resources, command_queue &commands);

} // namespace game::states::ui
