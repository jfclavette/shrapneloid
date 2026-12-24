#pragma once

#include <vector>

#include "game/aliases.h"
#include "game/resources/prefab_key.h"

namespace game::components {

struct guaranteed_drop {
  gr::prefab_key prefab;
  int count = 1;
};

struct possible_drop {
  gr::prefab_key prefab;
  int percent = 0;
};

struct drops {
  // Also would prefer a statically allocated type of some kind here.
  std::vector<guaranteed_drop> guaranteed;
  // At most one of these. Whatever is left of the 100% drops nothing.
  std::vector<possible_drop> one_of;
};

} // namespace game::components
