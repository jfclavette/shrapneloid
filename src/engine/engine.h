#pragma once

#include <raylib.h>
#include <type_traits>
#include <utility>

#include "utils/concat.h"
#include "utils/tuple_to_variant.h"

#include "commands/command_queue.h"
#include "engine/components/components.h"
#include "graphics.h"
#include "music.h"
#include "platform.h"
#include "resources/resource_container.h"
#include "resources/resources.h"
#include "world.h"

namespace engine {
template <typename GameComponents, typename GameResources> class engine_definition {
public:
  using all_components = utils::concat_t<GameComponents, component_list>;

  using world = ::engine::world<all_components>;
  using world_view = component_view<all_components>;
  using resource_container = ::engine::resource_container<utils::concat_t<GameResources, resource_list>>;
  using component_variant = utils::tuple_to_variant_t<all_components>;
  using command_queue = ::engine::commands::command_queue<world, component_variant>;
};

template <typename Definition> class engine {
public:
  // Resources that aren't provided are default-constructed.
  template <typename... Resources>
  explicit engine(const resources::configuration &config, Resources &&...resources) : platform_(config) {
    resources_.template get<resources::configuration>() = config;
    ((resources_.template get<std::decay_t<Resources>>() = std::forward<Resources>(resources)), ...);
  }

  engine(const engine &) = delete;
  engine &operator=(const engine &) = delete;

  // Runs until the game or the player asks to exit. The game provides
  // start(world, resources, commands), called once, and update() with the same
  // parameters, called every frame.
  template <typename Game> void run(Game &game) {
    const typename Definition::world_view view(world_);

    game.start(view, resources_, commands_);
    while (!exit_requested_ && !platform_.should_close()) {
      resources_.template get<resources::time>().update();
      game.update(view, resources_, commands_);
      commands::process_commands(*this, commands_);
      update_music(resources_, music_player());
      draw_frame(view, resources_, platform_);
    }
  }

  void set_exit_requested() { exit_requested_ = true; }
  void play_sound(resources::asset_key<resources::sound> sound) const {
    const auto &sounds = resources_.template get<resources::assets<resources::sound>>();
    PlaySound(sounds.get(sound).internal());
  }

  resources::music_player &music_player() noexcept { return resources_.template get<resources::music_player>(); }

  Definition::world &world() noexcept { return world_; }

private:
  // Declared before the resources, so it outlives the assets they hold.
  platform platform_;
  Definition::world world_;
  Definition::resource_container resources_;
  Definition::command_queue commands_{world_};
  bool exit_requested_ = false;
};
} // namespace engine
