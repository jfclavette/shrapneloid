#pragma once

#include <raylib.h>

namespace game {

// The velocity of what leaves a deflector: the further from the deflector's
// center, the more it's sent to that side, up to max_angle at the edges. Facing
// is -1 for up and 1 for down.
Vector2 aim_from_deflector(float offset_x, float half_width, float facing, float max_angle, float speed);

} // namespace game
