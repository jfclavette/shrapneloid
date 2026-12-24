#pragma once

namespace game::components {

// Sends off what bounces on it, aimed by where it was hit.
struct horizontal_deflector {
  float facing = -1.0F;   // The side things leave from: -1 is up, 1 is down.
  float max_angle = 0.0F; // How far from straight, at the edges. In radians.
};

} // namespace game::components
