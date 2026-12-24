#include "loading_screen.h"

#include <utility>

#include "engine/logging.h"

#include "game/actions.h"
#include "game/resources/level_data.h"
#include "game/states/events.h"
#include "game/states/ui/loading_screen.h"
#include "game/systems/gameplay/helpers/spawning.h"

namespace game::states {
namespace {
constexpr float start_level_fade_seconds = 0.5F;
} // namespace

void loading_screen::enter(world_view world, resource_container &resources, command_queue &commands) {
  // Clear out the level that was just won, if any.
  destroy_level(world, commands);

  auto &cd = resources.get<std::optional<gr::campaign_data>>();
  auto &ld = resources.get<std::optional<gr::level_data>>();

  // Don't let a failed load fall back to a previously loaded level.
  ld.reset();

  if (!cd) {
    engine::log_error("No campaign available to load a level from.");
    return;
  }

  if (advance_level) {
    ++cd->current_level_index;
  }

  auto loaded_level_data = cd->load_currently_selected_level();
  if (!loaded_level_data) {
    engine::log_error("{}", loaded_level_data.error());
    return;
  }
  ld = std::move(loaded_level_data.value());

  ui::spawn_level_introduction(resources, commands, *ld);
}

transition_request loading_screen::update(world_view /*world*/, const resource_container &resources,
                                          command_queue & /*commands*/) {
  // Loading failed (already logged), there is nothing to play.
  if (!resources.get<std::optional<gr::level_data>>()) {
    return make_transition(quit_to_menu_event{});
  }

  // We're done! Give the player some time to read the tutorial tips if they
  // want to.
  if (is_action_pressed(resources, actions::SKIP) || is_mouse_clicked(resources)) {
    return make_transition(load_finished_event{}, start_level_fade_seconds, start_level_fade_seconds);
  }

  return {};
}
} // namespace game::states
