#include "pause_menu.h"

#include "game/components/components.h"
#include "game/rendering_layers.h"
#include "game/resources/configuration.h"

namespace game::states::ui {

namespace {
// In the middle of the screen, on a panel that hides the game behind it.
constexpr menu_layout layout = {.center_y = 540.0F, .button_size = {380.0F, 70.0F}, .font_size = 50};
constexpr Vector2 panel_size = {476.0F, 346.0F};
constexpr Color panel_color = {30, 30, 30, 255};

void spawn_panel(const resource_container &resources, command_queue &commands) {
  const auto screen_width = static_cast<float>(resources.get<gr::configuration>().render_width);

  commands.spawn_entity({
      ec::position{.value = {screen_width * 0.5F, layout.center_y}},
      ec::filled_rectangle{.size = panel_size, .color = panel_color},
      rendering_layers::menu_panel,
      gc::state_entity{},
  });
}
} // namespace

menu spawn_pause_menu(resource_container &resources, command_queue &commands, std::span<const menu_option> options) {
  spawn_panel(resources, commands);
  return spawn_menu(resources, commands, options, layout);
}

} // namespace game::states::ui
