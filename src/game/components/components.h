#pragma once

#include <tuple>

#include "engine/components/components.h"
#include "game/aliases.h"
#include "utils/concat.h"
#include "utils/tuple_to_variant.h"

#include "attached_to.h"
#include "bounces.h"
#include "collectible.h"
#include "collector.h"
#include "deals_damage.h"
#include "drops.h"
#include "falls_on_death.h"
#include "gravity.h"
#include "health.h"
#include "horizontal_deflector.h"
#include "horizontal_steering.h"
#include "horizontally_resizable.h"
#include "keep_alive.h"
#include "launch_request.h"
#include "launchable.h"
#include "level_entity.h"
#include "material.h"
#include "nudge_from_horizontal.h"
#include "player_controlled.h"
#include "player_stat_label.h"
#include "prevent_win.h"
#include "score_value.h"
#include "sent_to_nearest_collector.h"
#include "splittable.h"
#include "state_entity.h"
#include "sticky.h"
#include "sticky_textures.h"
#include "target_speed.h"
#include "thrown_randomly.h"

namespace game {
using component_list =
    std::tuple<gc::adds_lives, gc::attached_to, gc::bounces, gc::changes_collector_stickiness, gc::collectible,
               gc::collector, gc::deals_damage, gc::horizontal_deflector, gc::drops, gc::falls_on_death, gc::gravity,
               gc::health, gc::keep_alive, gc::launchable, gc::launch_request, gc::level_entity, gc::material,
               gc::nudge_from_horizontal, gc::player_controlled, gc::player_stat_label, gc::prevent_win,
               gc::horizontally_resizable, gc::resizes_collector, gc::score_value, gc::sent_to_nearest_collector,
               gc::slows_down, gc::splits, gc::splittable, gc::state_entity, gc::horizontal_steering, gc::sticky,
               gc::sticky_textures, gc::target_speed, gc::thrown_randomly>;

using all_components = utils::concat_t<component_list, engine::component_list>;

using component_variant = utils::tuple_to_variant_t<all_components>;

} // namespace game
