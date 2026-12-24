#include "texture.h"

namespace engine::resources {

Texture load_smooth_texture(const char *path) {
  const Texture loaded = LoadTexture(path);
  SetTextureFilter(loaded, TEXTURE_FILTER_BILINEAR);
  // Keeps opposite edges from blending into each other.
  SetTextureWrap(loaded, TEXTURE_WRAP_CLAMP);
  return loaded;
}

Vector2 get_texture_dimensions(const texture &asset) {
  return Vector2{
      .x = static_cast<float>(asset.internal().width),
      .y = static_cast<float>(asset.internal().height),
  };
}

} // namespace engine::resources
