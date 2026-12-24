#include "configuration.h"

#include "game/actions.h"

namespace game::resources {
configuration::configuration() {
  key_mappings.resize(static_cast<size_t>(actions::COUNT), KEY_NULL);

  key_mappings[static_cast<size_t>(actions::CONFIRM)] = KEY_ENTER;
  key_mappings[static_cast<size_t>(actions::PAUSE)] = KEY_ESCAPE;
  key_mappings[static_cast<size_t>(actions::SKIP)] = KEY_SPACE;
  key_mappings[static_cast<size_t>(actions::LAUNCH)] = KEY_SPACE;
  key_mappings[static_cast<size_t>(actions::UP)] = KEY_UP;
  key_mappings[static_cast<size_t>(actions::DOWN)] = KEY_DOWN;
  key_mappings[static_cast<size_t>(actions::LEFT)] = KEY_LEFT;
  key_mappings[static_cast<size_t>(actions::RIGHT)] = KEY_RIGHT;
  key_mappings[static_cast<size_t>(actions::CHEAT_WIN_LEVEL)] = KEY_F1;
}

er::configuration extract_engine_configuration(const configuration &game_config) {
  return {.render_width = game_config.render_width, .render_height = game_config.render_height};
}

} // namespace game::resources
