#include "progress.h"

#include <algorithm>

#include "game/actions.h"
#include "game/collision_layers.h"

namespace game {

namespace {
// They keep their momentum and bounce off the walls, but don't do anything else
// anymore.
void start_falling(world_view world, const gr::configuration &config, command_queue &commands) {
  const float center_y = static_cast<float>(config.playing_field_height) * 0.5F;

  auto view = world.query<gc::falls_on_death, ec::position, ec::velocity>();
  for (auto [e, falls, position, velocity] : view) {
    // The mouse can move them much faster than this.
    if (const auto *steering = world.try_get<gc::horizontal_steering>(e)) {
      velocity.value.x = std::clamp(velocity.value.x, -steering->max_speed, steering->max_speed);
    }

    // -1 is up, 1 is down.
    const float fall_direction = position.value.y < center_y ? -1.0F : 1.0F;
    velocity.value.y = -fall_direction * falls.hop_speed;

    commands.add_component(e, gc::gravity{.acceleration = {0.0F, fall_direction * falls.gravity}});
    commands.add_component(e, gc::bounces{.layers = collision_layers::walls});
    commands.remove_component<gc::player_controlled>(e);
    commands.remove_component<gc::horizontal_steering>(e);
    commands.remove_component<gc::horizontal_deflector>(e);
    commands.remove_component<gc::collector>(e);
  }
}

void play_death_sounds(resource_container &resources, command_queue &commands) {
  auto &sounds = resources.get<er::assets<er::sound>>();
  commands.play_sound(sounds.load_asset("data/sounds/hit_heavy_003.ogg"));
  commands.play_sound(sounds.load_asset("data/sounds/death.ogg"));
}
} // namespace

void track_play_time(world_view world, resource_container &resources, command_queue & /*commands*/) {
  if (world.query<gc::player_controlled>().empty()) {
    return;
  }

  resources.get<gr::player>().play_seconds += resources.get<er::time>().frame_delta_seconds();
}

void cheat_from_input(world_view world, resource_container &resources, command_queue &commands) {
  if (!cheats_enabled || !is_action_pressed(resources, actions::CHEAT_WIN_LEVEL)) {
    return;
  }

  resources.get<gr::player>().has_cheated = true;
  auto view = world.query<gc::prevent_win>();
  for (auto [e, prevent_win] : view) {
    commands.remove_component<gc::prevent_win>(e);
  }
}

void check_death(world_view world, resource_container &resources, command_queue &commands) {
  const bool is_in_play = !world.query<gc::keep_alive>().empty();
  // Without control, the life is already lost and everything is falling.
  const bool is_falling = world.query<gc::player_controlled>().empty();
  if (is_in_play || is_falling) {
    return;
  }

  --resources.get<gr::player>().lives;
  for (auto [e, collectible] : world.query<gc::collectible>()) {
    commands.destroy_entity(e);
  }
  start_falling(world, resources.get<gr::configuration>(), commands);
  play_death_sounds(resources, commands);
}

} // namespace game
