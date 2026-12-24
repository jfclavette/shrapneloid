#pragma once

#include <raylib.h>

#include "engine/entity.h"

namespace game::components {

// Follows another entity, staying at the same offset from its position.
struct attached_to {
  engine::entity target = engine::null_entity;
  Vector2 offset{};
};

} // namespace game::components
