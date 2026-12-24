#pragma once

#include <cstdint>

// What kind of thing a collider is. They can be combined with |.
namespace game::collision_layers {
inline constexpr uint32_t walls = 1U << 0U;
inline constexpr uint32_t blocks = 1U << 1U;
// What aims the things that bounce on it, see the horizontal_deflector
// component.
inline constexpr uint32_t deflectors = 1U << 2U;
} // namespace game::collision_layers
