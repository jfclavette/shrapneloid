#pragma once

namespace game::components {

// Disappears when a collector touches it. What happens then depends on its
// other components: the effects below, and score_value.
struct collectible {};

// The effects. A collectible can have several.

struct adds_lives {
  int count = 0;
};

// Only affects the collector that touched it.
struct resizes_collector {
  float width_change = 0.0F; // In pixels. Negative makes it narrower.
};

// Only affects the collector that touched it.
struct changes_collector_stickiness {
  bool is_sticky = false;
};

// Affects everything that has a target speed.
struct slows_down {
  float factor = 1.0F;
  float min_speed = 0.0F; // Pixels per second. Doesn't slow down below it.
};

// Affects everything that's splittable.
struct splits {
  int copy_count = 0; // For each entity that's split.

  // How far copies turn away from the original, to either side. In radians.
  float min_angle = 0.0F;
  float max_angle = 0.0F;
};

} // namespace game::components
