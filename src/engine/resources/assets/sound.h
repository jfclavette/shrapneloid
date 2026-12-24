#pragma once

#include "raylib_asset.h"

namespace engine::resources {

using sound = raylib_asset<Sound, LoadSound, UnloadSound>;

} // namespace engine::resources
