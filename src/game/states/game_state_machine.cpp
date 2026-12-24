#include "game_state_machine.h"

#include "engine/logging.h"
#include "engine/resources/time.h"
#include "engine/resources/transition_overlay.h"
#include "utils/overload.h"

#include <algorithm>
#include <type_traits>
#include <utility>

namespace game {
namespace {
// How far along a fade is, from 0 to 1. A fade without a duration is complete.
float fade_progress(float elapsed, float duration) {
  return duration <= 0.0F ? 1.0F : std::clamp(elapsed / duration, 0.0F, 1.0F);
}
} // namespace

void game_state_machine::start(world_view world, resource_container &resources, command_queue &commands) {
  auto &textures = resources.get<er::assets<er::texture>>();
  auto &sounds = resources.get<er::assets<er::sound>>();

  resources.get<gr::contact_sound_registry>().initialize_hardcoded_sounds(sounds);
  resources.get<gr::prefab_registry>().initialize_hardcoded_prefab_registry(resources.get<gr::configuration>(),
                                                                            textures);

  enter_current_state(world, resources, commands);
}

void game_state_machine::enter_current_state(world_view world, resource_container &resources, command_queue &commands) {
  std::visit(
      [&](auto &s) {
        engine::log_info("Entered {} state", s.name);
        if constexpr (requires { &std::decay_t<decltype(s)>::enter; }) {
          s.enter(world, resources, commands);
        }
      },
      current_state_);
}

void game_state_machine::exit_current_state(world_view world, resource_container &resources, command_queue &commands) {
  std::visit(
      [&](auto &s) {
        engine::log_info("Exiting {} state", s.name);
        if constexpr (requires { &std::decay_t<decltype(s)>::exit; }) {
          s.exit(world, resources, commands);
        }
      },
      current_state_);

  for (auto [e, state_entity] : world.query<gc::state_entity>()) {
    commands.destroy_entity(e);
  }
}

void game_state_machine::update(world_view world, resource_container &resources, command_queue &commands) {
  // While a transition is active, only advance the fade/switch. This prevents
  // states from emitting additional transitions during fade.
  if (phase_ != transition_phase::none) {
    advance_transition(world, resources, commands);
    return;
  }

  auto request = std::visit(
      [&](auto &s) -> transition_request {
        if constexpr (requires { &std::decay_t<decltype(s)>::update; }) {
          return s.update(world, resources, commands);
        } else {
          return {};
        }
      },
      current_state_);

  if (request && resolve_next_state(request->event)) {
    begin_transition(std::move(*request), world, resources, commands);
  }
}

void game_state_machine::begin_transition(state_transition transition, world_view world, resource_container &resources,
                                          command_queue &commands) {
  transition_ = std::move(transition);
  fade_elapsed_ = 0.0F;

  if (transition_.fade_out_seconds > 0.0F) {
    phase_ = transition_phase::fading_out;
    return;
  }

  // No fade-out: switch now, then fade in from fully opaque if requested.
  switch_state(transition_.event, world, resources, commands);
  if (transition_.fade_in_seconds > 0.0F) {
    resources.get<er::transition_overlay>().alpha = 1.0F;
    phase_ = transition_phase::fading_in;
  }
}

void game_state_machine::advance_transition(world_view world, resource_container &resources, command_queue &commands) {
  auto &overlay = resources.get<er::transition_overlay>();
  fade_elapsed_ += static_cast<float>(resources.get<er::time>().frame_delta_seconds());

  if (phase_ == transition_phase::fading_out) {
    overlay.alpha = fade_progress(fade_elapsed_, transition_.fade_out_seconds);
    if (overlay.alpha >= 1.0F) {
      // Switch while the screen is covered. It stays covered for this frame and
      // the fade-in starts on the next one.
      switch_state(transition_.event, world, resources, commands);
      phase_ = transition_phase::fading_in;
      fade_elapsed_ = 0.0F;
    }
    return;
  }

  overlay.alpha = 1.0F - fade_progress(fade_elapsed_, transition_.fade_in_seconds);
  if (overlay.alpha <= 0.0F) {
    phase_ = transition_phase::none;
  }
}

void game_state_machine::switch_state(const game_event &event, world_view world, resource_container &resources,
                                      command_queue &commands) {
  auto next_state = resolve_next_state(event);
  if (!next_state) {
    return;
  }

  exit_current_state(world, resources, commands);
  current_state_ = std::move(*next_state);
  enter_current_state(world, resources, commands);
}

std::optional<game_state> game_state_machine::resolve_next_state(const game_event &event) {
  return std::visit(
      utils::overload{
          [](states::main_menu &, const start_game_event &) -> std::optional<game_state> {
            return states::loading_screen{};
          },
          [](states::main_menu &, const quit_game_event &) -> std::optional<game_state> { return states::shutdown{}; },
          [](states::loading_screen &, const load_finished_event &) -> std::optional<game_state> {
            return states::gameplay{};
          },
          [](states::loading_screen &, const quit_to_menu_event &) -> std::optional<game_state> {
            return states::main_menu{};
          },
          [](states::gameplay &, const level_won_event &) -> std::optional<game_state> {
            return states::loading_screen{.advance_level = true};
          },
          [](states::gameplay &, const campaign_won_event &) -> std::optional<game_state> {
            return states::end_screen{.message = "You Won!", .is_victory = true};
          },
          // Carries on with the same level.
          [](states::gameplay &current, const life_lost_event &) -> std::optional<game_state> { return current; },
          [](states::gameplay &, const game_over_event &) -> std::optional<game_state> {
            return states::end_screen{.message = "Game Over"};
          },
          [](states::end_screen &, const quit_to_menu_event &) -> std::optional<game_state> {
            return states::main_menu{};
          },
          [](states::gameplay &, const quit_to_menu_event &) -> std::optional<game_state> {
            return states::main_menu{};
          },
          [](states::gameplay &current, const toggle_pause_event &) -> std::optional<game_state> {
            return states::pause_menu{current};
          },
          [](states::pause_menu &menu, const toggle_pause_event &) -> std::optional<game_state> {
            return menu.suspended;
          },
          [](states::pause_menu &, const quit_to_menu_event &) -> std::optional<game_state> {
            return states::main_menu{};
          },
          [](states::pause_menu &, const quit_game_event &) -> std::optional<game_state> { return states::shutdown{}; },
          [](auto &, auto &&) -> std::optional<game_state> { return {}; },
      },
      current_state_, event);
}
} // namespace game
