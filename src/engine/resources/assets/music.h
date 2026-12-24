#pragma once

#include "raylib_asset.h"

namespace engine::resources {

// Streamed from its file while it plays, unlike sounds.
using music = raylib_asset<Music, LoadMusicStream, UnloadMusicStream>;

} // namespace engine::resources
