#pragma once

#include "raylib_asset.h"

namespace engine::resources {

// Smooth when it isn't drawn at its own size, instead of having uneven pixels.
Texture load_smooth_texture(const char *path);

// TODO: Probably want a texture atlas... but detached textures will do for now.
using texture = raylib_asset<Texture, load_smooth_texture, UnloadTexture>;

Vector2 get_texture_dimensions(const texture &asset);

} // namespace engine::resources
