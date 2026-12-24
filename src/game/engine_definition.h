#pragma once

#include "components/components.h"
#include "resources/resources.h"

#include "engine/engine.h"

namespace game {
using engine_definition = engine::engine_definition<component_list, resource_list>;
using world_view = engine_definition::world_view;
using resource_container = engine_definition::resource_container;
using command_queue = engine_definition::command_queue;
} // namespace game
