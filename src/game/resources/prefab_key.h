#pragma once

#include <cstddef>

namespace game::resources {

// Refers to a prefab in the prefab_registry, which hands them out.
struct prefab_key {
  size_t index;
};

} // namespace game::resources
