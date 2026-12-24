#include "music.h"

#include <raylib.h>

namespace engine {

void update_music(const resources_view &resources, resources::music_player &player) {
  const auto &musics = resources.get<resources::assets<resources::music>>();

  if (player.current != player.requested) {
    if (player.current) {
      StopMusicStream(musics.get(*player.current).internal());
    }
    if (player.requested) {
      PlayMusicStream(musics.get(*player.requested).internal());
    }
    player.current = player.requested;
  }

  if (!player.current) {
    return;
  }

  const Music &music = musics.get(*player.current).internal();
  if (player.is_paused) {
    PauseMusicStream(music);
    return;
  }

  const float fade = resources.get<resources::transition_overlay>().alpha;
  SetMusicVolume(music, player.volume * (1.0F - fade));
  ResumeMusicStream(music);
  UpdateMusicStream(music);
}

} // namespace engine
