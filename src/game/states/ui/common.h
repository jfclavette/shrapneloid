#pragma once

#include <cstddef>
#include <raylib.h>

#include <span>
#include <string>
#include <vector>

#include "game/engine_definition.h"
#include "game/states/events.h"

#include "game/aliases.h"

namespace game {

// As minutes and seconds, like 12:05.
std::string format_time(int total_seconds);

// With its name, like "Lives: 3".
std::string format_player_stat(const gr::player &player, gc::player_stat stat);

// For all text except the titles, which are white.
constexpr Color label_color = LIGHTGRAY;

// The font of all text.
er::asset_key<er::font> load_font(resource_container &resources);

// The lifetime is the tag that decides when it's destroyed: with the current
// state, or with the level.
engine::entity spawn_text(command_queue &commands, ec::text text, Vector2 center, component_variant lifetime);

// Spawns an image behind everything else, at its own size.
void spawn_background(resource_container &resources, command_queue &commands, const char *texture_path, Vector2 center,
                      component_variant lifetime);

// Spawns the horizontally centered title of the current state.
void spawn_title(resource_container &resources, command_queue &commands, const std::string &content, float center_y);

// Spawns a horizontally centered label for the current state.
void spawn_label(resource_container &resources, command_queue &commands, const std::string &content, int font_size,
                 float center_y, Color color = label_color);

// Same as a label, but broken into several left-aligned lines if it's wider
// than max_width. It grows down from top_y.
void spawn_wrapped_label(resource_container &resources, command_queue &commands, const std::string &content,
                         int font_size, float top_y, float max_width);

// A choice in a menu, and what choosing it leads to.
struct menu_option {
  const char *label;
  state_transition transition;
};

struct menu_layout {
  float center_y = 0.0F;
  Vector2 button_size{0.0F, 0.0F}; // Has to fit the longest label.
  int font_size = 0;
};

struct menu_button {
  engine::entity entity;
  state_transition transition;
};

// A column of buttons, one of which is selected.
struct menu {
  std::vector<menu_button> buttons;
  size_t selected_index = 0;
};

// Spawns a horizontally centered menu for the current state, with a button per
// option.
menu spawn_menu(resource_container &resources, command_queue &commands, std::span<const menu_option> options,
                const menu_layout &layout);

// Moves the selection with the keyboard or the mouse, with sounds. Returns the
// transition of the selected button once the player confirms it.
transition_request update_menu(world_view world, resource_container &resources, command_queue &commands, menu &menu);

} // namespace game
