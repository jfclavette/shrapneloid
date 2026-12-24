#pragma once

#include <tuple>

#include "collider.h"
#include "filled_rectangle.h"
#include "horizontal_three_sliced_sprite.h"
#include "layer.h"
#include "position.h"
#include "sprite.h"
#include "text.h"
#include "velocity.h"

namespace engine {
using component_list = std::tuple<components::collider, components::filled_rectangle, components::layer,
                                  components::sprite, components::text, components::horizontal_three_sliced_sprite,
                                  components::position, components::velocity>;
} // namespace engine
