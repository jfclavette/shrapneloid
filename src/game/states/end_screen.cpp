#include "end_screen.h"

#include <optional>

#include "game/actions.h"
#include "game/resources/player.h"
#include "game/resources/records.h"
#include "game/states/ui/end_screen.h"
#include "game/systems/gameplay/helpers/spawning.h"

namespace game::states {
namespace {
constexpr float quit_fade_seconds = 0.5F;

// Updates the records with the victory that just happened, and returns which
// ones it beat.
gr::beaten_records update_records(std::optional<gr::records> &records, const gr::player &player) {
  if (player.has_cheated) {
    return {};
  }

  const int play_seconds = static_cast<int>(player.play_seconds);

  // First one to play on the new machine!
  if (!records) {
    records = gr::records{.high_score = player.score, .fastest_seconds = play_seconds};
    return {.high_score = true, .fastest_time = true};
  }

  const gr::beaten_records beaten = {.high_score = player.score > records->high_score,
                                     .fastest_time = play_seconds < records->fastest_seconds};
  if (beaten.high_score) {
    records->high_score = player.score;
  }
  if (beaten.fastest_time) {
    records->fastest_seconds = play_seconds;
  }
  return beaten;
}
} // namespace

void end_screen::enter(world_view world, resource_container &resources, command_queue &commands) {
  destroy_level(world, commands);
  commands.stop_music();

  if (is_victory) {
    const auto beaten = update_records(resources.get<std::optional<gr::records>>(), resources.get<gr::player>());
    ui::spawn_victory_screen(resources, commands, message, beaten);
  } else {
    ui::spawn_defeat_screen(resources, commands, message);
  }
}

transition_request end_screen::update(world_view /*world*/, const resource_container &resources,
                                      command_queue & /*commands*/) {
  if (is_action_pressed(resources, actions::SKIP) || is_mouse_clicked(resources)) {
    return make_transition(quit_to_menu_event{}, quit_fade_seconds, quit_fade_seconds);
  }

  return {};
}
} // namespace game::states
