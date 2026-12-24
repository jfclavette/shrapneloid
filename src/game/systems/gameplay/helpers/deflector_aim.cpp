#include "deflector_aim.h"

#include <algorithm>
#include <cmath>

namespace game {

Vector2 aim_from_deflector(float offset_x, float half_width, float facing, float max_angle, float speed) {
  const float angle = std::clamp(offset_x / half_width, -1.0F, 1.0F) * max_angle;
  return {std::sin(angle) * speed, facing * std::cos(angle) * speed};
}

} // namespace game
