#pragma once

#include "engine/platform.h"
#include "engine/views.h"

namespace engine {

// Draws everything that's visible, scaled to fit the window.
void draw_frame(world_view world, const resources_view &resources, const platform &platform);

} // namespace engine
