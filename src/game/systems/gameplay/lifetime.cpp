#include "lifetime.h"

namespace game {

void destroy_out_of_bounds_entities(world_view world, resource_container &resources, command_queue &commands) {
  const auto &config = resources.get<gr::configuration>();
  const auto bottom = static_cast<float>(config.playing_field_height);

  auto view = world.query<ec::position, ec::velocity, ec::collider>();
  for (auto [e, position, velocity, collider] : view) {
    const float margin = collider.half_extents.y;
    const bool is_above = position.value.y + margin < 0.0F;
    const bool is_below = position.value.y - margin > bottom;
    if (is_above || is_below) {
      commands.destroy_entity(e);
    }
  }
}

} // namespace game
