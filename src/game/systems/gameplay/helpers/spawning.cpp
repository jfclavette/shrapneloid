#include "spawning.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <format>
#include <optional>
#include <raymath.h>
#include <string_view>
#include <utility>

#include "engine/logging.h"
#include "engine/random.h"

namespace game {

namespace {
using spawn_result = std::expected<void, std::string>;

// TODO: Same as we should load the prefabs from somewhere, level representation
// should also be data-driven.
constexpr auto empty_grid_spot = '.';
constexpr auto char_to_prefab_name = std::to_array<std::pair<char, std::string_view>>({
    {'o', "Normal Block"},
    {'x', "Hard Block"},
    {'*', "Very Hard Block"},
    {'#', "Indestructible Block"},
});

std::optional<std::string_view> prefab_name_for(char character) {
  const auto it = std::ranges::find(char_to_prefab_name, character, &std::pair<char, std::string_view>::first);

  if (it != char_to_prefab_name.end()) {
    return it->second;
  }

  return std::nullopt;
}

// Spawns a prefab that gets its size from the level: walls and blocks.
spawn_result spawn_sized(const gr::prefab_registry &registry, command_queue &commands, std::string_view name,
                         const Rectangle &bounds) {
  auto prefab = registry.instantiate(name);
  if (!prefab) {
    return std::unexpected(prefab.error());
  }

  const Vector2 half = {bounds.width * 0.5F, bounds.height * 0.5F};
  prefab->set(ec::position{.value = {bounds.x + half.x, bounds.y + half.y}});
  if (auto *collider = prefab->find<ec::collider>()) {
    collider->half_extents = half;
  }
  if (auto *sprite = prefab->find<ec::sprite>()) {
    sprite->size = {bounds.width, bounds.height};
  }

  commands.spawn_entity(std::move(prefab->components));
  return {};
}

// The top-left corner of the block grid: centered between the side walls, below
// the rows that the level skips.
std::expected<Vector2, std::string> find_grid_origin(const gr::level_data &level, const gr::configuration &config) {
  if (level.width == 0 || level.height == 0) {
    return std::unexpected("Level data has zero width/height");
  }

  const auto wall = static_cast<float>(config.wall_thickness);
  const auto field_width = static_cast<float>(config.playing_field_width);
  const auto field_height = static_cast<float>(config.playing_field_height);
  const auto block_height = static_cast<float>(config.block_height);
  const float grid_width = static_cast<float>(level.width) * static_cast<float>(config.block_width);
  const float grid_height = static_cast<float>(level.height) * block_height;

  const Vector2 origin = {std::floor((field_width - grid_width) * 0.5F),
                          static_cast<float>(level.top_offset) * block_height};
  if (grid_width > field_width - (wall * 2.0F) || origin.y + grid_height > field_height) {
    return std::unexpected("Level grid does not fit in play area");
  }
  return origin;
}

// Walls cover the sides of the playing field. The top and the bottom are open,
// it's up to the level to close them off with paddles or blocks.
spawn_result spawn_walls(const gr::prefab_registry &registry, const gr::configuration &config,
                         command_queue &commands) {
  const auto wall = static_cast<float>(config.wall_thickness);
  const auto width = static_cast<float>(config.playing_field_width);
  const auto height = static_cast<float>(config.playing_field_height);

  const auto walls = std::to_array<Rectangle>({
      {0.0F, 0.0F, wall, height},
      {width - wall, 0.0F, wall, height},
  });

  for (const auto &bounds : walls) {
    if (auto result = spawn_sized(registry, commands, "Wall Collision", bounds); !result) {
      return result;
    }
  }
  return {};
}

// Spawns a ball resting at a random point on the paddle. The paddle is still
// waiting to be spawned, so what's needed from it is passed in.
spawn_result spawn_ball(const gr::prefab_registry &registry, engine::entity paddle, Vector2 paddle_position,
                        float paddle_facing, const ec::collider &paddle_collider, command_queue &commands) {
  auto prefab = registry.instantiate("Ball");
  if (!prefab) {
    return std::unexpected(prefab.error());
  }

  auto *attached = prefab->find<gc::attached_to>();
  const auto *collider = prefab->find<ec::collider>();
  if (attached == nullptr || collider == nullptr) {
    return std::unexpected("The 'Ball' prefab needs an attached_to and a collider");
  }

  // Anywhere on the paddle, as long as the whole ball is on it.
  const auto max_offset = static_cast<int>(std::max(0.0F, paddle_collider.half_extents.x - collider->half_extents.x));
  const auto offset_x = static_cast<float>(engine::random_int(-max_offset, max_offset));

  attached->target = paddle;
  attached->offset = {offset_x, paddle_facing * (paddle_collider.half_extents.y + collider->half_extents.y)};

  // Levels are visible before they start updating, while they fade in.
  prefab->set(ec::position{.value = paddle_position + attached->offset});
  commands.spawn_entity(std::move(prefab->components));
  return {};
}

// Paddles start centered, facing up or down into the playing field, with a ball
// resting on them.
spawn_result spawn_paddle_with_ball(const gr::prefab_registry &registry, const gr::configuration &config,
                                    float center_y, float facing, command_queue &commands) {
  auto prefab = registry.instantiate("Paddle");
  if (!prefab) {
    return std::unexpected(prefab.error());
  }

  auto *deflector = prefab->find<gc::horizontal_deflector>();
  const auto *collider = prefab->find<ec::collider>();
  if (deflector == nullptr || collider == nullptr) {
    return std::unexpected("The 'Paddle' prefab needs a horizontal_deflector and a collider");
  }

  const Vector2 position = {static_cast<float>(config.playing_field_width) * 0.5F, center_y};
  const ec::collider paddle_collider = *collider;
  deflector->facing = facing;
  prefab->set(ec::position{.value = position});

  const auto paddle_entity = commands.spawn_entity(std::move(prefab->components));
  return spawn_ball(registry, paddle_entity, position, facing, paddle_collider, commands);
}

// Blocks that can't be spawned are logged and left out.
void spawn_blocks(const gr::level_data &level, Vector2 origin, const gr::prefab_registry &registry,
                  const gr::configuration &config, command_queue &commands) {
  const auto block_width = static_cast<float>(config.block_width);
  const auto block_height = static_cast<float>(config.block_height);

  for (size_t y = 0; y < level.height; ++y) {
    for (size_t x = 0; x < level.width; ++x) {
      const char character = level.get_data_at(x, y);
      if (character == empty_grid_spot) {
        continue;
      }

      const auto name = prefab_name_for(character);
      if (!name) {
        engine::log_error("Unknown block '{}' in level data, skipping.", character);
        continue;
      }

      const Rectangle bounds = {origin.x + (static_cast<float>(x) * block_width),
                                origin.y + (static_cast<float>(y) * block_height), block_width, block_height};
      if (auto result = spawn_sized(registry, commands, *name, bounds); !result) {
        engine::log_error("{}, skipping block.", result.error());
      }
    }
  }
}
} // namespace

spawn_result spawn_paddles(const gr::level_data &level, const gr::prefab_registry &registry,
                           const gr::configuration &config, command_queue &commands) {
  const auto field_height = static_cast<float>(config.playing_field_height);
  const float edge_distance = static_cast<float>(config.block_height) * 1.5F;

  if (level.has_second_paddle) {
    auto result = spawn_paddle_with_ball(registry, config, edge_distance, 1.0F, commands);
    if (!result) {
      return result;
    }
  }

  return spawn_paddle_with_ball(registry, config, field_height - edge_distance, -1.0F, commands);
}

spawn_result spawn_level(const gr::level_data &level, const gr::prefab_registry &registry,
                         const gr::configuration &config, command_queue &commands) {
  const auto grid_origin = find_grid_origin(level, config);
  if (!grid_origin) {
    return std::unexpected(grid_origin.error());
  }

  return spawn_walls(registry, config, commands)
      .and_then([&] { return spawn_paddles(level, registry, config, commands); })
      .transform([&] { spawn_blocks(level, *grid_origin, registry, config, commands); });
}

void destroy_level(world_view world, command_queue &commands) {
  for (auto [e, level_entity] : world.query<gc::level_entity>()) {
    commands.destroy_entity(e);
  }
}

} // namespace game
