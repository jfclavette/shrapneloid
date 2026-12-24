#pragma once

#include <optional>
#include <utility>
#include <variant>

namespace game {
// Events
struct start_game_event {};
struct load_finished_event {};
struct level_won_event {};
struct campaign_won_event {};
struct life_lost_event {};
struct game_over_event {};
struct toggle_pause_event {};
struct quit_to_menu_event {};
struct quit_game_event {};

using game_event =
    std::variant<start_game_event, load_finished_event, level_won_event, campaign_won_event, life_lost_event,
                 game_over_event, toggle_pause_event, quit_to_menu_event, quit_game_event>;

struct state_transition {
  game_event event;
  float fade_out_seconds = 0.0F;
  float fade_in_seconds = 0.0F;
};

using transition_request = std::optional<state_transition>;

// Convenience helper for immediate transitions (no fade).
inline transition_request make_transition(game_event event, float fade_out_seconds = 0.0F,
                                          float fade_in_seconds = 0.0F) {
  return state_transition{
      .event = std::move(event), .fade_out_seconds = fade_out_seconds, .fade_in_seconds = fade_in_seconds};
}
} // namespace game
