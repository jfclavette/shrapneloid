#pragma once

#include "engine/components/layer.h"
#include "game/aliases.h"

// From back to front. Everything else is on layer 0.
namespace game::rendering_layers {
inline constexpr ec::layer background{-1};
inline constexpr ec::layer collectibles{1};
inline constexpr ec::layer menu_panel{2};
inline constexpr ec::layer menu_buttons{3};
} // namespace game::rendering_layers
