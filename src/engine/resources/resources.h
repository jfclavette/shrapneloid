#pragma once

#include <tuple>

#include "assets.h"
#include "assets/font.h"
#include "assets/music.h"
#include "assets/sound.h"
#include "assets/texture.h"
#include "configuration.h"
#include "input.h"
#include "music_player.h"
#include "time.h"
#include "transition_overlay.h"

namespace engine {
using resource_list =
    std::tuple<resources::time, resources::input, resources::configuration, resources::assets<resources::sound>,
               resources::assets<resources::texture>, resources::assets<resources::font>,
               resources::assets<resources::music>, resources::music_player, resources::transition_overlay>;
} // namespace engine
