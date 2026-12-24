#pragma once

#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

#include "engine/entity.h"
#include "utils/overload.h"

#include "commands.h"

namespace engine::commands {
template <typename World, typename ComponentVariant> class command_queue {
public:
  using component_variant = ComponentVariant;
  using command_type = command<ComponentVariant>;

  explicit command_queue(World &world) noexcept : world_(&world) {}

  // Components changes that would, say, change view iteration
  // if modified while iterating are deferred. The returned entity can be used
  // in commands right away, but it won't impact anything observable by
  // systems until the creation is processed. Same goes for component operations
  // below.
  engine::entity spawn_entity(std::vector<component_variant> components) {
    const auto e = world_->reserve_entity();
    pending_commands_.push_back(commands::spawn_entity<component_variant>{e, std::move(components)});
    return e;
  }

  void destroy_entity(engine::entity e) { pending_commands_.push_back(commands::destroy_entity{e}); }

  void add_component(engine::entity e, component_variant component) {
    pending_commands_.push_back(commands::add_component<component_variant>{e, std::move(component)});
  }

  template <typename T> void remove_component(engine::entity e) {
    pending_commands_.push_back(
        commands::remove_component<component_variant>{e, component_variant(std::in_place_type<T>)});
  }

  // Quits the game. We can do whatever shutdown we need in response.
  void request_exit() { pending_commands_.push_back(exit{}); }

  // This starts over if the sound is already playing.
  void play_sound(resources::asset_key<resources::sound> sound) {
    pending_commands_.push_back(commands::play_sound{sound});
  }

  // Loops until it's stopped. Carries on from where it was if it's paused.
  void play_music(resources::asset_key<resources::music> music, float volume) {
    pending_commands_.push_back(commands::play_music{music, volume});
  }

  // Pauses playback
  void pause_music() { pending_commands_.push_back(commands::pause_music{}); }

  // It starts over the next time it's played.
  void stop_music() { pending_commands_.push_back(commands::stop_music{}); }

  std::vector<command_type> &commands() { return pending_commands_; }

private:
  World *world_;
  std::vector<command_type> pending_commands_;
};

template <typename Engine, typename Commands> void process_commands(Engine &engine, Commands &commands) {
  std::vector<typename Commands::command_type> drain;
  std::swap(drain, commands.commands());
  engine.world().create_reserved_entities();

  const auto add_to = [&engine](entity e, auto &component) {
    std::visit([&](auto &c) { engine.world().template add_component<std::decay_t<decltype(c)>>(e, std::move(c)); },
               component);
  };

  for (auto &command : drain) {
    std::visit(utils::overload{
                   [&engine](exit &) { engine.set_exit_requested(); },
                   [&engine](play_sound &play) { engine.play_sound(play.sound); },
                   [&engine](play_music &play) {
                     auto &player = engine.music_player();
                     player.requested = play.music;
                     player.volume = play.volume;
                     player.is_paused = false;
                   },
                   [&engine](pause_music &) { engine.music_player().is_paused = true; },
                   [&engine](stop_music &) { engine.music_player().requested.reset(); },
                   [&](spawn_entity<typename Commands::component_variant> &spawn) {
                     for (auto &component : spawn.components) {
                       add_to(spawn.entity, component);
                     }
                   },
                   [&engine](destroy_entity &destroy) { engine.world().destroy_entity(destroy.entity); },
                   [&](add_component<typename Commands::component_variant> &add) {
                     // An earlier command may have destroyed the entity.
                     if (engine.world().is_alive(add.entity)) {
                       add_to(add.entity, add.component);
                     }
                   },
                   [&engine](remove_component<typename Commands::component_variant> &remove) {
                     std::visit(
                         [&](auto &c) {
                           using component_type = std::decay_t<decltype(c)>;
                           engine.world().template remove_component<component_type>(remove.entity);
                         },
                         remove.type);
                   },
               },
               command);
  }
}
} // namespace engine::commands
