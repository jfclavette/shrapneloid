#pragma once

namespace game::components {

// Asks for something that's resting to be launched. See launch_resting().
struct launch_request {
  float angle_offset = 0.0F; // In radians, added to where it's aimed.
};

} // namespace game::components
