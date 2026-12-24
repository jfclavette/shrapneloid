#pragma once

#include <span>

#include "game/engine_definition.h"
#include "game/states/ui/common.h"

namespace game::states::ui {

// Spawns the logo, with the menu below it.
menu spawn_main_menu(resource_container &resources, command_queue &commands, std::span<const menu_option> options);

} // namespace game::states::ui
