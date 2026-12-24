#pragma once

#include "game/engine_definition.h"
#include "game/resources/records.h"

namespace game::states::ui {

// Shows the message and the final score.
void spawn_defeat_screen(resource_container &resources, command_queue &commands, const char *message);

// Also shows the play time and the records. The ones that were just beaten are
// replaced by a special message.
void spawn_victory_screen(resource_container &resources, command_queue &commands, const char *message,
                          const gr::beaten_records &beaten);

} // namespace game::states::ui
