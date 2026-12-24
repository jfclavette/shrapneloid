#pragma once

#include <cstdint>

#include "game/collision_layers.h"

namespace game::components {

// Bounces off colliders on these layers. Deflectors also aim it.
struct bounces {
  // The layers it bounces off. It passes through the others.
  uint32_t layers = collision_layers::walls | collision_layers::blocks | collision_layers::deflectors;
};

} // namespace game::components
