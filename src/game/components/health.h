#pragma once

#include <vector>

#include "engine/resources/assets.h"
#include "engine/resources/assets/texture.h"
#include "game/aliases.h"

namespace game::components {

struct health {
  int value = 0;

  // What it looks like as it loses health, one texture per point: the first is
  // for 1 health left, then 2, and so on. Its look doesn't change without them.
  // TODO: This should really be moved outside the component in some sort of registry,
  // But it'll be fine for now. Also this should be some sort of static storage even
  // if it stayed like this.
  std::vector<er::asset_key<er::texture>> damage_textures{};
};

} // namespace game::components
