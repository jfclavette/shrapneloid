#include "actions.h"

namespace game {
namespace {
KeyboardKey key_for(const resource_container &resources, actions action) {
  return resources.get<gr::configuration>().key_mappings[static_cast<size_t>(action)];
}
} // namespace

bool is_action_pressed(const resource_container &resources, actions action) {
  return resources.get<er::input>().is_key_pressed(key_for(resources, action));
}

bool is_action_down(const resource_container &resources, actions action) {
  return resources.get<er::input>().is_key_down(key_for(resources, action));
}

bool is_mouse_clicked(const resource_container &resources) {
  return resources.get<er::input>().is_mouse_button_pressed(MOUSE_BUTTON_LEFT);
}
} // namespace game
