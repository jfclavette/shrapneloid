#include "graphics.h"

#include <algorithm>
#include <cmath>
#include <raylib.h>
#include <set>

namespace engine {
namespace {
// The top-left corner of something of the given size, centered on a position.
Vector2 top_left(Vector2 center, Vector2 size) { return {center.x - (size.x * 0.5F), center.y - (size.y * 0.5F)}; }

// Draws the whole texture, stretched to fill the destination.
void draw_texture(const Texture &texture, const Rectangle &destination) {
  const Rectangle source = {
      .x = 0.0F, .y = 0.0F, .width = static_cast<float>(texture.width), .height = static_cast<float>(texture.height)};
  DrawTexturePro(texture, source, destination, Vector2{0.0F, 0.0F}, 0.0F, WHITE);
}

void draw_sprite(Vector2 center, const components::sprite &sprite, const resources::texture &texture) {
  const bool has_size = sprite.size.x > 0.0F && sprite.size.y > 0.0F;
  const Vector2 size = has_size ? sprite.size : resources::get_texture_dimensions(texture);
  const Vector2 corner = top_left(center, size);
  draw_texture(texture.internal(), {corner.x, corner.y, size.x, size.y});
}

// Scales the left and right caps to the height, and stretches the middle
// between them to fill the width.
void draw_horizontal_three_sliced(Vector2 center_position, const Texture &left, const Texture &center,
                                  const Texture &right, Vector2 size) {
  const float left_width = static_cast<float>(left.width) * size.y / static_cast<float>(left.height);
  const float right_width = static_cast<float>(right.width) * size.y / static_cast<float>(right.height);
  const float center_width = size.x - left_width - right_width;
  const Vector2 corner = top_left(center_position, size);
  const float center_x = corner.x + left_width;

  draw_texture(left, {corner.x, corner.y, left_width, size.y});
  draw_texture(center, {center_x, corner.y, center_width, size.y});
  draw_texture(right, {center_x + center_width, corner.y, right_width, size.y});
}

void draw_text(Vector2 center, const components::text &text, const resources::font &font) {
  const Vector2 corner = top_left(center, components::get_text_dimensions(text, font));
  // Whole pixels keep the text sharp.
  const Vector2 position = {std::floor(corner.x), std::floor(corner.y)};
  DrawTextEx(font.internal(), text.content.c_str(), position, static_cast<float>(text.font_size),
             static_cast<float>(text.spacing), text.color);
}

int get_layer(world_view world, entity e) {
  const auto *layer = world.try_get<components::layer>(e);
  return layer != nullptr ? layer->value : 0;
}

// Calls draw(position, drawable) for everything on the layer that has this
// component.
template <typename Drawable, typename Draw> void draw_all_on_layer(world_view world, int layer_value, Draw draw) {
  auto view = world.query<components::position, Drawable>();
  for (auto [e, position, drawable] : view) {
    if (get_layer(world, e) == layer_value) {
      draw(position.value, drawable);
    }
  }
}

void draw_layer(world_view world, const resources_view &resources, int layer_value) {
  const auto &textures = resources.get<resources::assets<resources::texture>>();
  const auto &fonts = resources.get<resources::assets<resources::font>>();

  draw_all_on_layer<components::sprite>(world, layer_value, [&](Vector2 center, const components::sprite &sprite) {
    draw_sprite(center, sprite, textures.get(sprite.texture));
  });

  draw_all_on_layer<components::horizontal_three_sliced_sprite>(
      world, layer_value, [&](Vector2 center, const components::horizontal_three_sliced_sprite &sliced) {
        draw_horizontal_three_sliced(center, textures.get(sliced.left).internal(),
                                     textures.get(sliced.center).internal(), textures.get(sliced.right).internal(),
                                     {sliced.width, sliced.height});
      });

  draw_all_on_layer<components::filled_rectangle>(
      world, layer_value, [](Vector2 center, const components::filled_rectangle &rectangle) {
        DrawRectangleV(top_left(center, rectangle.size), rectangle.size, rectangle.color);
      });

  draw_all_on_layer<components::text>(world, layer_value, [&](Vector2 center, const components::text &text) {
    draw_text(center, text, fonts.get(text.font));
  });
}

// Painter's algorithm. There shouldn't be that many layers.
void draw(world_view world, const resources_view &resources) {
  std::set<int> layers = {0};
  auto view = world.query<components::layer>();
  for (auto [e, layer] : view) {
    layers.insert(layer.value);
  }

  for (const int layer_value : layers) {
    draw_layer(world, resources, layer_value);
  }
}

} // namespace

void draw_frame(world_view world, const resources_view &resources, const platform &platform) {
  const auto &config = resources.get<resources::configuration>();
  const RenderTexture2D target = platform.target();

  // Below is slightly modified from raylib's examples.
  const Rectangle dest_rect = find_viewport(config);

  // Source rectangle (NOTE: negative height flips the OpenGL texture
  // vertically!).
  const Rectangle source_rect = {.x = 0.0F,
                                 .y = 0.0F,
                                 .width = static_cast<float>(target.texture.width),
                                 .height = static_cast<float>(-target.texture.height)};

  // Render to virtual canvas.
  BeginTextureMode(target);
  ClearBackground(BLACK);
  draw(world, resources);
  EndTextureMode();

  // Draw the scaled virtual canvas to the window.
  BeginDrawing();
  // Color of the letterboxing if necessary.
  ClearBackground(BLACK);

  // The canvas is already blended, so its colors must not be multiplied by its
  // alpha again. That would darken everything translucent.
  BeginBlendMode(BLEND_ALPHA_PREMULTIPLY);
  DrawTexturePro(target.texture, source_rect, dest_rect, Vector2{0.0F, 0.0F}, 0.0F, WHITE);
  EndBlendMode();

  const auto &overlay = resources.get<resources::transition_overlay>();
  if (overlay.alpha > 0.0F) {
    const unsigned char a = static_cast<unsigned char>(std::clamp(overlay.alpha, 0.0F, 1.0F) * 255.0F);
    Color c = overlay.color;
    c.a = a;
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), c);
  }

  EndDrawing();
}

} // namespace engine
