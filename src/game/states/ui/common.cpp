#include "common.h"

#include "game/actions.h"
#include "game/rendering_layers.h"

#include <format>
#include <optional>
#include <sstream>
#include <string>
#include <utility>

namespace game {

namespace {
constexpr float button_spacing = 20.0F;
constexpr int font_load_size = 152; // No text is drawn larger than this.
constexpr int title_font_size = 152;
// The letters nearly touch by default, which makes longer text hard to read.
constexpr int wrapped_label_spacing = 3;

constexpr Color button_color = BLACK;
constexpr Color selected_button_color = {60, 60, 60, 255};

Color get_button_color(bool is_selected) { return is_selected ? selected_button_color : button_color; }

engine::entity spawn_button(command_queue &commands, ec::text text, Vector2 position, Vector2 size, bool is_selected) {
  return commands.spawn_entity({
      ec::position{.value = position},
      ec::filled_rectangle{.size = size, .color = get_button_color(is_selected)},
      rendering_layers::menu_buttons,
      std::move(text),
      gc::state_entity{},
  });
}

// Breaks the text into lines between words, so that it fits. Keeps the line
// breaks it already has. A word that's too long on its own still gets a line.
void wrap_text(ec::text &text, const er::font &font, float max_width) {
  std::istringstream paragraphs(text.content);
  std::string wrapped;

  std::string paragraph;
  while (std::getline(paragraphs, paragraph)) {
    // Only the current paragraph is measured.
    text.content.clear();

    std::istringstream words(paragraph);
    std::string word;
    while (words >> word) {
      if (text.content.empty()) {
        text.content = word;
        continue;
      }

      const std::string previous = text.content;
      text.content += ' ' + word;
      if (ec::get_text_dimensions(text, font).x > max_width) {
        text.content = previous + '\n' + word;
      }
    }

    if (!wrapped.empty()) {
      wrapped += '\n';
    }
    wrapped += text.content;
  }

  text.content = wrapped;
}

void play_sound(resource_container &resources, command_queue &commands, const char *path) {
  auto &sounds = resources.get<er::assets<er::sound>>();
  commands.play_sound(sounds.load_asset(path));
}

void spawn_centered_text(const resource_container &resources, command_queue &commands, ec::text text, float center_y) {
  const auto screen_width = static_cast<float>(resources.get<gr::configuration>().render_width);
  spawn_text(commands, std::move(text), {screen_width * 0.5F, center_y}, gc::state_entity{});
}

bool is_inside_button(world_view world, engine::entity button, Vector2 position) {
  const auto *button_position = world.try_get<ec::position>(button);
  const auto *rectangle = world.try_get<ec::filled_rectangle>(button);
  if (button_position == nullptr || rectangle == nullptr) {
    return false;
  }

  const Vector2 size = rectangle->size;
  const Rectangle bounds = {.x = button_position->value.x - (size.x * 0.5F),
                            .y = button_position->value.y - (size.y * 0.5F),
                            .width = size.x,
                            .height = size.y};
  return CheckCollisionPointRec(position, bounds);
}

// The index of the button under the mouse, if there is one.
std::optional<size_t> find_hovered_button(world_view world, const resource_container &resources, const menu &menu) {
  const Vector2 mouse_position = resources.get<er::input>().mouse_position(resources.get<er::configuration>());

  for (size_t i = 0; i < menu.buttons.size(); ++i) {
    if (is_inside_button(world, menu.buttons[i].entity, mouse_position)) {
      return i;
    }
  }
  return std::nullopt;
}

bool has_mouse_moved(const resource_container &resources) {
  const Vector2 delta = resources.get<er::input>().mouse_delta();
  return delta.x != 0.0F || delta.y != 0.0F;
}

// Goes back around at both ends.
void move_selection_with_keyboard(const resource_container &resources, menu &menu) {
  const size_t button_count = menu.buttons.size();
  if (is_action_pressed(resources, actions::UP)) {
    menu.selected_index = (menu.selected_index + button_count - 1) % button_count;
  } else if (is_action_pressed(resources, actions::DOWN)) {
    menu.selected_index = (menu.selected_index + 1) % button_count;
  }
}

void update_button_colors(world_view world, const menu &menu) {
  for (size_t i = 0; i < menu.buttons.size(); ++i) {
    auto *rectangle = world.try_get<ec::filled_rectangle>(menu.buttons[i].entity);
    if (rectangle != nullptr) {
      rectangle->color = get_button_color(i == menu.selected_index);
    }
  }
}
} // namespace

std::string format_time(int total_seconds) { return std::format("{}:{:02}", total_seconds / 60, total_seconds % 60); }

std::string format_player_stat(const gr::player &player, gc::player_stat stat) {
  switch (stat) {
  case gc::player_stat::LIVES:
    return std::format("Lives: {}", player.lives);
  case gc::player_stat::SCORE:
    return std::format("Score: {}", player.score);
  case gc::player_stat::PLAY_TIME:
    return std::format("Time: {}", format_time(static_cast<int>(player.play_seconds)));
  }
  std::unreachable();
}

er::asset_key<er::font> load_font(resource_container &resources) {
  return resources.get<er::assets<er::font>>().load_asset("data/fonts/staatliches.ttf", font_load_size);
}

engine::entity spawn_text(command_queue &commands, ec::text text, Vector2 center, component_variant lifetime) {
  return commands.spawn_entity({ec::position{.value = center}, std::move(text), std::move(lifetime)});
}

void spawn_background(resource_container &resources, command_queue &commands, const char *texture_path, Vector2 center,
                      component_variant lifetime) {
  auto &textures = resources.get<er::assets<er::texture>>();
  commands.spawn_entity({
      ec::position{.value = center},
      ec::sprite{.texture = textures.load_asset(texture_path)},
      rendering_layers::background,
      std::move(lifetime),
  });
}

void spawn_title(resource_container &resources, command_queue &commands, const std::string &content, float center_y) {
  spawn_centered_text(resources, commands,
                      {.font = load_font(resources), .font_size = title_font_size, .content = content}, center_y);
}

void spawn_label(resource_container &resources, command_queue &commands, const std::string &content, int font_size,
                 float center_y, Color color) {
  spawn_centered_text(resources, commands,
                      {.font = load_font(resources), .font_size = font_size, .color = color, .content = content},
                      center_y);
}

void spawn_wrapped_label(resource_container &resources, command_queue &commands, const std::string &content,
                         int font_size, float top_y, float max_width) {
  ec::text text = {.font = load_font(resources),
                   .font_size = font_size,
                   .spacing = wrapped_label_spacing,
                   .color = label_color,
                   .content = content};
  const auto &font = resources.get<er::assets<er::font>>().get(text.font);

  wrap_text(text, font, max_width);
  const float height = ec::get_text_dimensions(text, font).y;
  spawn_centered_text(resources, commands, std::move(text), top_y + (height * 0.5F));
}

menu spawn_menu(resource_container &resources, command_queue &commands, std::span<const menu_option> options,
                const menu_layout &layout) {
  const auto font = load_font(resources);
  const auto screen_width = static_cast<float>(resources.get<gr::configuration>().render_width);
  const float distance = layout.button_size.y + button_spacing;
  const float last_index = static_cast<float>(options.size()) - 1.0F;

  menu spawned;
  Vector2 position = {screen_width * 0.5F, layout.center_y - (last_index * distance * 0.5F)};
  for (const auto &option : options) {
    const bool is_selected = spawned.buttons.empty(); // The first one.
    const auto button = spawn_button(
        commands, {.font = font, .font_size = layout.font_size, .color = label_color, .content = option.label},
        position, layout.button_size, is_selected);
    spawned.buttons.push_back({.entity = button, .transition = option.transition});
    position.y += distance;
  }
  return spawned;
}

transition_request update_menu(world_view world, resource_container &resources, command_queue &commands, menu &menu) {
  const size_t previous_index = menu.selected_index;
  move_selection_with_keyboard(resources, menu);

  // A mouse that's just resting on a button must not get in the way of the
  // keyboard.
  const auto hovered_index = find_hovered_button(world, resources, menu);
  const bool is_button_clicked = hovered_index && is_mouse_clicked(resources);
  if (hovered_index && (has_mouse_moved(resources) || is_button_clicked)) {
    menu.selected_index = *hovered_index;
  }

  if (menu.selected_index != previous_index) {
    play_sound(resources, commands, "data/sounds/menu_move.ogg");
  }
  update_button_colors(world, menu);

  if (!is_action_pressed(resources, actions::CONFIRM) && !is_button_clicked) {
    return {};
  }
  play_sound(resources, commands, "data/sounds/menu_confirm.ogg");
  return menu.buttons[menu.selected_index].transition;
}

} // namespace game
