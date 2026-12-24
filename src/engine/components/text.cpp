#include "text.h"

#include <raylib.h>

namespace engine::components {

Vector2 get_text_dimensions(const text &text, const resources::font &font) {
  return MeasureTextEx(font.internal(), text.content.c_str(), static_cast<float>(text.font_size),
                       static_cast<float>(text.spacing));
}

} // namespace engine::components
