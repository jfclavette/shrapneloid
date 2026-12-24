#include "main_menu.h"

#include "engine/resources/assets/texture.h"
#include "game/components/components.h"
#include "game/resources/configuration.h"

namespace game::states::ui {

namespace {
constexpr auto logo_path = "data/textures/shrapneloid_logo.png";

// Below the logo.
constexpr menu_layout layout = {.center_y = 870.0F, .button_size = {364.0F, 100.0F}, .font_size = 86};

// At the top, above the menu.
void spawn_logo(resource_container &resources, command_queue &commands) {
  auto &textures = resources.get<er::assets<er::texture>>();
  const Vector2 logo_size = er::get_texture_dimensions(textures.get(textures.load_asset(logo_path)));
  const auto screen_width = static_cast<float>(resources.get<gr::configuration>().render_width);
  spawn_background(resources, commands, logo_path, {screen_width * 0.5F, logo_size.y * 0.5F}, gc::state_entity{});
}
} // namespace

menu spawn_main_menu(resource_container &resources, command_queue &commands, std::span<const menu_option> options) {
  spawn_logo(resources, commands);
  return spawn_menu(resources, commands, options, layout);
}

} // namespace game::states::ui
