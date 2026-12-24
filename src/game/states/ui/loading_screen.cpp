#include "loading_screen.h"

#include "game/resources/configuration.h"
#include "game/states/ui/common.h"

namespace game::states::ui {

namespace {
constexpr float description_width = 0.7F; // Of the screen.
} // namespace

void spawn_level_introduction(resource_container &resources, command_queue &commands, const gr::level_data &level) {
  const auto &config = resources.get<gr::configuration>();
  const auto screen_width = static_cast<float>(config.render_width);
  const auto screen_height = static_cast<float>(config.render_height);

  spawn_title(resources, commands, level.name, screen_height * 0.165F);
  spawn_wrapped_label(resources, commands, level.description, 54, screen_height * 0.27F,
                      screen_width * description_width);
  spawn_label(resources, commands, "Press Space or Click", 76, screen_height * 0.91F);
}

} // namespace game::states::ui
