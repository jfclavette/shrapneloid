#pragma once

#include "engine/resources/assets.h"
#include "engine/resources/assets/texture.h"

namespace engine::components {

struct horizontal_three_sliced_sprite {
  resources::asset_key<resources::texture> left;
  resources::asset_key<resources::texture> center;
  resources::asset_key<resources::texture> right;
  float height = 0.0F; // The textures are scaled to it.
  float width = 0.0F;  // Including both ends. Only the center stretches.
};

} // namespace engine::components
