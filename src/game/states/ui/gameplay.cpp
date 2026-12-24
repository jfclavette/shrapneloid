#include "gameplay.h"

#include <format>
#include <optional>
#include <string>
#include <utility>

#include "game/components/components.h"
#include "game/resources/configuration.h"
#include "game/resources/player.h"
#include "game/resources/records.h"
#include "game/states/ui/common.h"

namespace game::states::ui {

namespace {
// The side panel has two blocks of labels, which are centered as a whole: the
// current game, and the records to beat.
constexpr float game_block_y_with_records = 380.0F;
constexpr float records_block_y = 710.0F;
constexpr float side_label_spacing = 80.0F;
constexpr float record_label_spacing = 65.0F;

constexpr int side_label_font_size = 76;
// Smaller, so that high scores with many digits still fit.
constexpr int record_label_font_size = 57;

// Centered in the space to the right of the playing field.
engine::entity spawn_side_label(resource_container &resources, command_queue &commands, std::string content,
                                float center_y, int font_size = side_label_font_size) {
  const auto &config = resources.get<gr::configuration>();
  const auto center_x = static_cast<float>(config.playing_field_width + config.render_width) * 0.5F;

  return spawn_text(
      commands,
      {.font = load_font(resources), .font_size = font_size, .color = label_color, .content = std::move(content)},
      {center_x, center_y}, gc::level_entity{});
}

// Kept up to date by update_side_panel(), once the level starts.
void spawn_stat_label(resource_container &resources, command_queue &commands, gc::player_stat stat, float center_y) {
  const auto label =
      spawn_side_label(resources, commands, format_player_stat(resources.get<gr::player>(), stat), center_y);
  commands.add_component(label, gc::player_stat_label{stat});
}
} // namespace

// The textures are the size of the area that they cover.
void spawn_backgrounds(resource_container &resources, command_queue &commands) {
  const auto &config = resources.get<gr::configuration>();
  const auto field_width = static_cast<float>(config.playing_field_width);
  const auto screen_width = static_cast<float>(config.render_width);
  const float center_y = static_cast<float>(config.render_height) * 0.5F;

  spawn_background(resources, commands, "data/textures/background_playing_field.png", {field_width * 0.5F, center_y},
                   gc::level_entity{});
  spawn_background(resources, commands, "data/textures/background_side_panel.png",
                   {(field_width + screen_width) * 0.5F, center_y}, gc::level_entity{});
}

void spawn_side_panel(resource_container &resources, command_queue &commands) {
  const auto &config = resources.get<gr::configuration>();
  const auto &records = resources.get<std::optional<gr::records>>();

  // There is nothing to beat before the first victory.
  const float game_block_y = records ? game_block_y_with_records : static_cast<float>(config.render_height) * 0.5F;

  spawn_stat_label(resources, commands, gc::player_stat::LIVES, game_block_y - side_label_spacing);
  spawn_stat_label(resources, commands, gc::player_stat::SCORE, game_block_y);
  spawn_stat_label(resources, commands, gc::player_stat::PLAY_TIME, game_block_y + side_label_spacing);

  if (records) {
    spawn_side_label(resources, commands, "To Beat", records_block_y - record_label_spacing);
    spawn_side_label(resources, commands, std::format("High Score: {}", records->high_score), records_block_y,
                     record_label_font_size);
    spawn_side_label(resources, commands, std::format("Best Time: {}", format_time(records->fastest_seconds)),
                     records_block_y + record_label_spacing, record_label_font_size);
  }
}

} // namespace game::states::ui
