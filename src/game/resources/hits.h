#pragma once

#include <raylib.h>
#include <vector>

#include "engine/entity.h"

namespace game::resources {

// Something moving that touched something else. Collision systems record these,
// and other systems react to them. For this game, we always know whose role is
// which. This is not general. One entity is doing the hitting and the other is
// reacting.
struct hit {
  engine::entity mover;
  engine::entity target;
  Vector2 offset{}; // From the target's center to the mover's, when they touched.
};

// Everything that was hit during the current frame.
using hits = std::vector<hit>;

} // namespace game::resources
