#include "end_screen.h"

#include <format>
#include <optional>

#include "game/resources/configuration.h"
#include "game/resources/player.h"
#include "game/states/ui/common.h"

namespace game::states::ui {

namespace {
constexpr int label_font_size = 76;
constexpr Color new_record_color = GOLD;

float get_screen_height(const resource_container &resources) {
  return static_cast<float>(resources.get<gr::configuration>().render_height);
}

void spawn_result(resource_container &resources, command_queue &commands, const char *message, float title_y) {
  spawn_title(resources, commands, message, title_y);
  spawn_label(resources, commands, std::format("Final Score: {}", resources.get<gr::player>().score), label_font_size,
              title_y + (get_screen_height(resources) * 0.15F));
}

void spawn_records(resource_container &resources, command_queue &commands, const gr::records &records,
                   const gr::beaten_records &beaten) {
  const float screen_height = get_screen_height(resources);

  const float high_score_y = screen_height * 0.63F;
  if (beaten.high_score) {
    spawn_label(resources, commands, "New High Score!", label_font_size, high_score_y, new_record_color);
  } else {
    spawn_label(resources, commands, std::format("High Score: {}", records.high_score), label_font_size, high_score_y);
  }

  const float fastest_time_y = screen_height * 0.7F;
  if (beaten.fastest_time) {
    spawn_label(resources, commands, "New Best Time!", label_font_size, fastest_time_y, new_record_color);
  } else {
    spawn_label(resources, commands, std::format("Best Time: {}", format_time(records.fastest_seconds)),
                label_font_size, fastest_time_y);
  }
}
} // namespace

void spawn_defeat_screen(resource_container &resources, command_queue &commands, const char *message) {
  spawn_result(resources, commands, message, get_screen_height(resources) * 0.5F);
}

void spawn_victory_screen(resource_container &resources, command_queue &commands, const char *message,
                          const gr::beaten_records &beaten) {
  const float screen_height = get_screen_height(resources);

  // Higher than after a defeat, because there are records below.
  spawn_result(resources, commands, message, screen_height * 0.3F);

  const int play_seconds = static_cast<int>(resources.get<gr::player>().play_seconds);
  spawn_label(resources, commands, std::format("Time: {}", format_time(play_seconds)), label_font_size,
              screen_height * 0.52F);

  // There are none if every victory so far used the cheat.
  if (const auto &records = resources.get<std::optional<gr::records>>()) {
    spawn_records(resources, commands, *records, beaten);
  }
}

} // namespace game::states::ui
