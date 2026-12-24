#include "platform.h"

#include <algorithm>

#include "config.h"

namespace engine {

platform::platform(const resources::configuration &config) {
  SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_RESIZABLE);

  // 1:1 rendering because at least on wayland at 60 FPS SOMETHING was killing
  // me.
  InitWindow(config.render_width, config.render_height, PROJECT_NAME);

  BeginDrawing();
  ClearBackground(BLACK);
  EndDrawing();

  // Text isn't readable any smaller than this.
  SetWindowMinSize(config.render_width / 4, config.render_height / 4);

  target_ = LoadRenderTexture(config.render_width, config.render_height);
  SetTextureFilter(target_.texture, TEXTURE_FILTER_BILINEAR);

  // We handle quitting ourselves.
  SetExitKey(KEY_NULL);

  InitAudioDevice();
}

platform::~platform() {
  CloseAudioDevice();
  UnloadRenderTexture(target_);
  CloseWindow();
}

bool platform::should_close() const { return WindowShouldClose(); }

Rectangle find_viewport(const resources::configuration &config) {
  const auto window_width = static_cast<float>(GetScreenWidth());
  const auto window_height = static_cast<float>(GetScreenHeight());
  const auto render_width = static_cast<float>(config.render_width);
  const auto render_height = static_cast<float>(config.render_height);

  const float scale = std::min(window_width / render_width, window_height / render_height);
  const float width = render_width * scale;
  const float height = render_height * scale;

  return {.x = (window_width - width) * 0.5F, .y = (window_height - height) * 0.5F, .width = width, .height = height};
}

Vector2 window_to_game(Vector2 window_position, const resources::configuration &config) {
  const Rectangle viewport = find_viewport(config);
  const float scale = viewport.width / static_cast<float>(config.render_width);
  return {(window_position.x - viewport.x) / scale, (window_position.y - viewport.y) / scale};
}

} // namespace engine
