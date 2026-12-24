#pragma once

#include <span>

#include "game/engine_definition.h"
#include "game/states/ui/common.h"

namespace game::states::ui {

// Spawns the menu in the middle of the screen, on top of the paused game.
menu spawn_pause_menu(resource_container &resources, command_queue &commands, std::span<const menu_option> options);

} // namespace game::states::ui
