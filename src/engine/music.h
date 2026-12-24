#pragma once

#include "engine/resources/music_player.h"
#include "engine/views.h"

namespace engine {

// Plays, pauses or stops the music as requested, and fades it along with the
// screen. Has to run every frame, because it streams what's about to play.
void update_music(const resources_view &resources, resources::music_player &player);

} // namespace engine
