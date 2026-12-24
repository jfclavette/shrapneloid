#include "main_menu.h"

#include "engine/logging.h"
#include "game/components/components.h"
#include "game/resources/campaign_data.h"
#include "game/resources/configuration.h"
#include "game/states/events.h"
#include "game/states/ui/common.h"
#include "game/states/ui/main_menu.h"
#include "game/systems/gameplay/helpers/spawning.h"

#include <array>
#include <optional>

namespace game::states {

namespace {
constexpr float start_fade_seconds = 0.5F;

constexpr auto menu_options = std::to_array<menu_option>({
    {.label = "New Game",
     .transition = {.event = start_game_event{},
                    .fade_out_seconds = start_fade_seconds,
                    .fade_in_seconds = start_fade_seconds}},
    {.label = "Quit", .transition = {.event = quit_game_event{}}},
});
} // namespace

void main_menu::enter(world_view world, resource_container &resources, command_queue &commands) {
  // Clear out the level that was quit from the pause menu, if any.
  destroy_level(world, commands);

  auto &music = resources.get<er::assets<er::music>>();
  commands.play_music(music.load_asset("data/music/syzygy.ogg"), resources.get<gr::configuration>().music_volume);

  resources.get<gr::player>() = {.lives = resources.get<gr::configuration>().starting_lives};

  // TODO: This is a bit hacky. We'd need some form of campaign select UI or
  // bake the default campaign into some data... Also, we hard set the current
  // (next, really) level to index 0. Might want to do something different if we
  // add a load/save system. But then we'd lose on some quarters!
  auto &cd = resources.get<std::optional<gr::campaign_data>>();

  auto loaded_campaign_data = gr::load_campaign_data("data/campaigns/main.campaign");

  if (loaded_campaign_data) {
    loaded_campaign_data->current_level_index = 0;
    cd = std::move(loaded_campaign_data.value());
  } else {
    engine::log_error("{}", loaded_campaign_data.error());
    commands.request_exit(); // There is nothing to play without it.
  }

  menu_ = ui::spawn_main_menu(resources, commands, menu_options);
}

transition_request main_menu::update(world_view world, resource_container &resources, command_queue &commands) {
  return update_menu(world, resources, commands, menu_);
}

void main_menu::exit(world_view /*world*/, resource_container & /*resources*/, command_queue &commands) {
  commands.stop_music();
}
} // namespace game::states
