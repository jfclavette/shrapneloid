#pragma once

namespace game::components {

enum class material_kind {
  BALL,
  PADDLE,
  WALL,
  GREEN_BLOCK,
  SILVER_BLOCK,
  GOLD_BLOCK,
  METAL_BLOCK,
  COLLECTIBLE,
  SHRAPNEL,
};

// What the entity is made of. The contact_sound_registry resource says how two
// materials sound when they touch.
struct material {
  material_kind kind;
};

} // namespace game::components
