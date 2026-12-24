#pragma once

#include <variant>
#include <vector>

#include "engine/entity.h"
#include "engine/resources/assets.h"
#include "engine/resources/assets/music.h"
#include "engine/resources/assets/sound.h"

// What systems can ask for. See command_queue for what each one does.
namespace engine::commands {

struct exit {};

struct play_sound {
  resources::asset_key<resources::sound> sound;
};

struct play_music {
  resources::asset_key<resources::music> music;
  float volume = 1.0F;
};

struct pause_music {};

struct stop_music {};

template <typename ComponentVariant> struct spawn_entity {
  engine::entity entity;
  std::vector<ComponentVariant> components;
};

struct destroy_entity {
  engine::entity entity;
};

// Creates a single component on an entity.
template <typename ComponentVariant> struct add_component {
  engine::entity entity;
  ComponentVariant component;
};

template <typename ComponentVariant> struct remove_component {
  engine::entity entity;
  ComponentVariant type; // Only identifies which component type to remove.
};

} // namespace engine::commands

namespace engine {

template <typename ComponentVariant>
using command = std::variant<commands::exit, commands::play_sound, commands::play_music, commands::pause_music,
                             commands::stop_music, commands::spawn_entity<ComponentVariant>, commands::destroy_entity,
                             commands::add_component<ComponentVariant>, commands::remove_component<ComponentVariant>>;

} // namespace engine
