#pragma once

#include "engine/resources/assets.h"
#include "engine/resources/assets/texture.h"
#include "game/aliases.h"

namespace game::components {

struct three_sliced_look {
  er::asset_key<er::texture> left;
  er::asset_key<er::texture> center;
  er::asset_key<er::texture> right;
};

// What a three-sliced sprite looks like, depending on whether it's sticky.
struct sticky_textures {
  three_sliced_look normal;
  three_sliced_look sticky;
};

} // namespace game::components
