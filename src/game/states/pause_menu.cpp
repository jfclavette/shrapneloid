#include "pause_menu.h"

#include <array>

#include "game/actions.h"
#include "game/states/events.h"
#include "game/states/ui/common.h"
#include "game/states/ui/pause_menu.h"

namespace game::states {

namespace {
constexpr float quit_fade_seconds = 0.5F;

constexpr auto menu_options = std::to_array<menu_option>({
    {.label = "Continue", .transition = {.event = toggle_pause_event{}}},
    {.label = "Quit to Main Menu",
     .transition = {.event = quit_to_menu_event{},
                    .fade_out_seconds = quit_fade_seconds,
                    .fade_in_seconds = quit_fade_seconds}},
    {.label = "Quit Game", .transition = {.event = quit_game_event{}}},
});
} // namespace

void pause_menu::enter(world_view /*world*/, resource_container &resources, command_queue &commands) {
  options = ui::spawn_pause_menu(resources, commands, menu_options);
}

transition_request pause_menu::update(world_view world, resource_container &resources, command_queue &commands) {
  if (is_action_pressed(resources, actions::PAUSE)) {
    return make_transition(toggle_pause_event{});
  }

  return update_menu(world, resources, commands, options);
}
} // namespace game::states
