#include "drops.h"

#include <cmath>
#include <limits>
#include <optional>
#include <raylib.h>
#include <utility>
#include <vector>

#include "engine/random.h"

namespace game {

namespace {
std::optional<gr::prefab_key> pick_drop(const std::vector<gc::possible_drop> &possible_drops) {
  int roll = engine::random_int(0, 99);
  for (const auto &drop : possible_drops) {
    if (roll < drop.percent) {
      return drop.prefab;
    }
    roll -= drop.percent;
  }
  return std::nullopt;
}

void spawn_drop(const gr::prefab_registry &prefabs, gr::prefab_key key, Vector2 position, command_queue &commands) {
  auto drop = prefabs.instantiate(key);
  drop.set(ec::position{.value = position});
  commands.spawn_entity(std::move(drop.components));
}

// The vertical direction to the nearest collector: -1 is up, 1 is down.
float find_collector_direction(world_view world, float y) {
  float direction = 1.0F;
  float nearest_distance = std::numeric_limits<float>::max();

  auto view = world.query<gc::collector, ec::position>();
  for (auto [e, collector, position] : view) {
    const float distance = std::abs(position.value.y - y);
    if (distance < nearest_distance) {
      nearest_distance = distance;
      direction = position.value.y < y ? -1.0F : 1.0F;
    }
  }
  return direction;
}
} // namespace

void spawn_drops(world_view world, resource_container &resources, command_queue &commands) {
  const auto &prefabs = resources.get<gr::prefab_registry>();
  auto view = world.query<gc::drops, gc::health, ec::position>();
  for (auto [e, drops, hp, position] : view) {
    if (hp.value > 0) {
      continue;
    }

    const auto picked = pick_drop(drops.one_of);
    if (picked) {
      spawn_drop(prefabs, *picked, position.value, commands);
    }

    for (const auto &drop : drops.guaranteed) {
      for (int i = 0; i < drop.count; ++i) {
        spawn_drop(prefabs, drop.prefab, position.value, commands);
      }
    }
  }
}

void apply_initial_velocities(world_view world, resource_container & /*resources*/, command_queue &commands) {

  // Give their initial velocities to randomly thrown things.
  for (auto [e, thrown, velocity] : world.query<gc::thrown_randomly, ec::velocity>()) {
    const float angle = engine::random_float(0.0F, 2.0F * PI);
    const auto speed = static_cast<float>(engine::random_int(thrown.min_speed, thrown.max_speed));
    velocity.value = {std::cos(angle) * speed, std::sin(angle) * speed};
    commands.remove_component<gc::thrown_randomly>(e);
  }

  // Things like power ups that need to fly towards the collector, (in that case, the paddle).
  for (auto [e, sent, position, velocity] : world.query<gc::sent_to_nearest_collector, ec::position, ec::velocity>()) {
    velocity.value = {0.0F, find_collector_direction(world, position.value.y) * sent.speed};
    commands.remove_component<gc::sent_to_nearest_collector>(e);
  }
}

} // namespace game
