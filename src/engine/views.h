#pragma once

#include "engine/components/components.h"
#include "engine/resources/resource_container.h"
#include "engine/resources/resources.h"
#include "engine/world.h"

namespace engine {

// What engine systems see of the game: only the engine's own components and
// resources.
using world_view = component_view<component_list>;
using resources_view = resource_container_view<resource_list>;

} // namespace engine
