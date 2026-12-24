#pragma once

#include "raylib_asset.h"

namespace engine::resources {

// Text looks blurry when it's drawn larger than the size its font is loaded at.
inline Font load_font(const char *path, int size) {
  Font font = LoadFontEx(path, size, nullptr, 0);

  // Most text is drawn smaller than that, and looks jagged without these.
  GenTextureMipmaps(&font.texture);
  SetTextureFilter(font.texture, TEXTURE_FILTER_TRILINEAR);
  return font;
}

using font = raylib_asset<Font, load_font, UnloadFont, int>;

} // namespace engine::resources
