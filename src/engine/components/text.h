#pragma once

#include "engine/resources/assets.h"
#include "engine/resources/assets/font.h"
#include <raylib.h>
#include <string>

namespace engine::components {

// Drawn centered on the entity.
struct text {
  resources::asset_key<resources::font> font;
  int font_size = 24;
  int spacing = 1;
  Color color = WHITE;

  // Not ideal, probably want some string interning, but it'd probably sit
  // behind a full localization system anyway.
  std::string content;
};

Vector2 get_text_dimensions(const text &text, const resources::font &font);

} // namespace engine::components
