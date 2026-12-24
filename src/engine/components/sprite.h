#pragma once

#include <raylib.h>

#include "engine/resources/assets.h"
#include "engine/resources/assets/texture.h"

namespace engine::components {

struct sprite {
  resources::asset_key<resources::texture> texture;
  // The texture is stretched to it. If omitted, use the texture size.
  Vector2 size{};
};

} // namespace engine::components
