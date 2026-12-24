#include "side_panel.h"

#include "game/states/ui/common.h"

namespace game {

void update_side_panel(world_view world, resource_container &resources, command_queue & /*commands*/) {
  const auto &player = resources.get<gr::player>();

  auto view = world.query<gc::player_stat_label, ec::text>();
  for (auto [e, label, text] : view) {
    text.content = format_player_stat(player, label.stat);
  }
}

} // namespace game
