#pragma once

namespace game::components {

// Never moves flatter than this. It would bounce between the walls for too long
// otherwise.
struct nudge_from_horizontal {
  float min_steepness = 0.0F; // From horizontal, in radians.
};

} // namespace game::components
