#include "gameplay.h"

#include <optional>

#include "engine/logging.h"

#include "game/actions.h"
#include "game/components/components.h"
#include "game/states/events.h"
#include "game/states/ui/gameplay.h"
#include "game/systems/gameplay/collectibles.h"
#include "game/systems/gameplay/collisions.h"
#include "game/systems/gameplay/damage.h"
#include "game/systems/gameplay/drops.h"
#include "game/systems/gameplay/helpers/spawning.h"
#include "game/systems/gameplay/lifetime.h"
#include "game/systems/gameplay/movement.h"
#include "game/systems/gameplay/progress.h"
#include "game/systems/gameplay/resting.h"
#include "game/systems/gameplay/side_panel.h"
#include "game/systems/gameplay/sounds.h"

namespace game::states {

namespace {
constexpr float end_fade_seconds = 0.5F;
} // namespace

// Creates the actual level. Resources are already loaded.
bool gameplay::create_level(resource_container &resources, command_queue &commands) {
  const auto &pr = resources.get<gr::prefab_registry>();
  const auto &ld = resources.get<std::optional<gr::level_data>>().value();
  const auto &config = resources.get<gr::configuration>();

  if (auto result = spawn_level(ld, pr, config, commands); !result) {
    engine::log_error("{}", result.error());
    return false;
  }

  ui::spawn_backgrounds(resources, commands);
  ui::spawn_side_panel(resources, commands);
  return true;
}

void gameplay::enter(world_view world, resource_container &resources, command_queue &commands) {
  resources.get<er::input>().set_cursor_captured(true);

  const auto &ld = resources.get<std::optional<gr::level_data>>();
  if (!ld) {
    engine::log_error("Trying to initialize the gameplay state but no level data available.");
    return;
  }

  // Carries on after the pause menu, and from one level to the next.
  auto &music = resources.get<er::assets<er::music>>();
  commands.play_music(music.load_asset("data/music/the_delusion_of_illusion.ogg"),
                      resources.get<gr::configuration>().music_volume);

  if (!level_created_) {
    level_created_ = create_level(resources, commands);
    return;
  }

  // The previous ones fell off the screen when a life was lost.
  if (world.query<gc::falls_on_death>().empty()) {
    auto result =
        spawn_paddles(*ld, resources.get<gr::prefab_registry>(), resources.get<gr::configuration>(), commands);
    if (!result) {
      engine::log_error("{}", result.error());
      level_created_ = false;
    }
  }
}
//
// Actual gameplay update loop.
//
transition_request gameplay::update(world_view world, resource_container &resources, command_queue &commands) {
  if (!level_created_) {
    return make_transition(quit_to_menu_event{});
  }

  // A life was lost, and the falling paddles have left the screen.
  if (world.query<gc::falls_on_death>().empty()) {
    if (resources.get<gr::player>().lives > 0) {
      return make_transition(life_lost_event{}, end_fade_seconds, end_fade_seconds);
    }
    return make_transition(game_over_event{}, end_fade_seconds, end_fade_seconds);
  }

  // Pause the game on lost focus
  if (is_action_pressed(resources, actions::PAUSE) || !resources.get<er::input>().is_window_focused()) {
    return make_transition(toggle_pause_event{});
  }

  if (world.query<gc::prevent_win>().empty()) {
    const auto &campaign = resources.get<std::optional<gr::campaign_data>>();
    if (campaign && campaign->has_next_level()) {
      return make_transition(level_won_event{}, end_fade_seconds, end_fade_seconds);
    }
    return make_transition(campaign_won_event{}, end_fade_seconds, end_fade_seconds);
  }

  track_play_time(world, resources, commands);
  steer_from_input(world, resources, commands);
  launch_from_input(world, resources, commands);
  cheat_from_input(world, resources, commands);

  apply_initial_velocities(world, resources, commands);

  // Move everything, recording what was hit along the way, simulating multiple subframes so we
  // don't have tunneling. In a good engine, that would happen in a proper physics subsystem.
  resources.get<gr::hits>().clear();
  split_frame_into_steps(world, resources, commands);
  const int step_count = resources.get<gr::simulation_step>().count_per_frame;

  for (int i = 0; i < step_count; ++i) {
    nudge_from_horizontal(world, resources, commands);
    move_entities(world, resources, commands);
    bounce_off_surfaces(world, resources, commands);
    bounce_off_deflectors(world, resources, commands);
    follow_targets(world, resources, commands);
  }

  detect_collected(world, resources, commands);
  score_collected(world, resources, commands);
  destroy_collected(world, resources, commands);

  // React to the hits.
  play_hit_sounds(world, resources, commands);
  damage_on_hit(world, resources, commands);

  // Powerups.
  apply_added_lives(world, resources, commands);
  apply_resizing(world, resources, commands);
  apply_stickiness(world, resources, commands);
  apply_slowing(world, resources, commands);
  apply_splitting(world, resources, commands);

  // Handle stuck things. Needs to happen after apply_stickiness.
  catch_on_hit(world, resources, commands);
  keep_resting_on_targets(world, resources, commands);

  // After everything that starts a launch or catches, so a launch can't be
  // started again or undone while it's happening.
  launch_resting(world, resources, commands);

  // Clean up what's broken or gone.
  update_damage_textures(world, resources, commands);
  spawn_drops(world, resources, commands);
  destroy_broken_entities(world, resources, commands);
  destroy_out_of_bounds_entities(world, resources, commands);
  update_sticky_textures(world, resources, commands);

  check_death(world, resources, commands);
  update_side_panel(world, resources, commands);

  return {};
}

void gameplay::exit(world_view /*world*/, resource_container &resources, command_queue &commands) {
  // This does not mean the level is over. We can be going to the pause screen, or dying. Don't clean stuff up.
  resources.get<er::input>().set_cursor_captured(false);
  commands.pause_music();
}
} // namespace game::states
