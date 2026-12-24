#include "sounds.h"

#include "engine/random.h"

namespace game {

void play_hit_sounds(world_view world, resource_container &resources, command_queue &commands) {
  const auto &contact_sounds = resources.get<gr::contact_sound_registry>();
  const auto &hits = resources.get<gr::hits>();
  for (const auto &hit : hits) {
    const auto *mover = world.try_get<gc::material>(hit.mover);
    const auto *target = world.try_get<gc::material>(hit.target);
    if (mover == nullptr || target == nullptr) {
      continue;
    }

    const auto variants = contact_sounds.get_sounds(mover->kind, target->kind);
    if (variants.empty()) {
      continue;
    }

    const int last = static_cast<int>(variants.size()) - 1;
    const auto picked = static_cast<size_t>(engine::random_int(0, last));
    commands.play_sound(variants[picked]);
  }
}

} // namespace game
