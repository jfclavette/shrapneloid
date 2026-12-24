#pragma once

#include <optional>
#include <variant>

#include "end_screen.h"
#include "events.h"
#include "gameplay.h"
#include "loading_screen.h"
#include "main_menu.h"
#include "pause_menu.h"
#include "shutdown.h"

namespace game {
// States have a name and any of enter(), update() and exit(). Entities they spawn
// with a state_entity component are destroyed when they exit.
using game_state = std::variant<states::main_menu, states::loading_screen, states::gameplay, states::pause_menu,
                                states::end_screen, states::shutdown>;

class game_state_machine {
public:
  void start(world_view world, resource_container &resources, command_queue &commands);
  void update(world_view world, resource_container &resources, command_queue &commands);

private:
  enum class transition_phase { none, fading_out, fading_in };

  void enter_current_state(world_view world, resource_container &resources, command_queue &commands);
  void exit_current_state(world_view world, resource_container &resources, command_queue &commands);
  void begin_transition(state_transition transition, world_view world, resource_container &resources,
                        command_queue &commands);
  void advance_transition(world_view world, resource_container &resources, command_queue &commands);
  void switch_state(const game_event &event, world_view world, resource_container &resources, command_queue &commands);

  // The state the event leads to, or nothing if the current state ignores it.
  std::optional<game_state> resolve_next_state(const game_event &event);

  game_state current_state_ = states::main_menu{};
  transition_phase phase_ = transition_phase::none;
  state_transition transition_{};
  float fade_elapsed_ = 0.0F;
};
} // namespace game
