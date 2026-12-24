#include "damage.h"

#include <cstddef>

namespace game {

void damage_on_hit(world_view world, resource_container &resources, command_queue & /*commands*/) {
  const auto &hits = resources.get<gr::hits>();
  for (const auto &hit : hits) {
    const auto *damage = world.try_get<gc::deals_damage>(hit.mover);
    auto *hp = world.try_get<gc::health>(hit.target);
    if (damage != nullptr && hp != nullptr) {
      hp->value -= damage->amount;
    }
  }
}

void update_damage_textures(world_view world, resource_container & /*resources*/, command_queue & /*commands*/) {
  auto view = world.query<gc::health, ec::sprite>();
  for (auto [e, hp, sprite] : view) {
    if (hp.value <= 0) {
      continue; // About to be destroyed.
    }

    const auto texture_index = static_cast<size_t>(hp.value - 1);
    if (texture_index < hp.damage_textures.size()) {
      sprite.texture = hp.damage_textures[texture_index];
    }
  }
}

void destroy_broken_entities(world_view world, resource_container & /*resources*/, command_queue &commands) {
  auto view = world.query<gc::health>();
  for (auto [e, hp] : view) {
    if (hp.value <= 0) {
      commands.destroy_entity(e);
    }
  }
}

} // namespace game
