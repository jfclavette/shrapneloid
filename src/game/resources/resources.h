#pragma once

#include <optional>
#include <tuple>

#include "engine/resources/resources.h"
#include "game/aliases.h"

#include "configuration.h"
#include "contact_sound_registry.h"
#include "game/resources/campaign_data.h"
#include "game/resources/level_data.h"
#include "hits.h"
#include "player.h"
#include "prefab_registry.h"
#include "records.h"
#include "simulation_step.h"

namespace game {
using resource_list =
    std::tuple<gr::configuration, gr::prefab_registry, std::optional<gr::campaign_data>, std::optional<gr::level_data>,
               gr::contact_sound_registry, gr::player, std::optional<gr::records>, gr::hits, gr::simulation_step>;

} // namespace game
