#pragma once

#include <raylib.h>

namespace engine::components {

struct filled_rectangle {
  Vector2 size{0.0F, 0.0F};
  Color color{WHITE};
};

} // namespace engine::components
