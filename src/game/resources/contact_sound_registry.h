#pragma once

#include <map>
#include <span>
#include <utility>
#include <vector>

#include "engine/resources/assets.h"
#include "engine/resources/assets/sound.h"
#include "game/aliases.h"
#include "game/components/material.h"

namespace game::resources {

class contact_sound_registry {
public:
  using sound_key = er::asset_key<er::sound>;

  void initialize_hardcoded_sounds(er::assets<er::sound> &sounds);

  // The sounds to pick from when two materials touch, in either order. Empty if
  // they don't make any.
  std::span<const sound_key> get_sounds(gc::material_kind a, gc::material_kind b) const;

private:
  using material_pair = std::pair<gc::material_kind, gc::material_kind>;

  void set_sounds(gc::material_kind a, gc::material_kind b, std::vector<sound_key> sounds);

  std::map<material_pair, std::vector<sound_key>> sounds_;
};

} // namespace game::resources
