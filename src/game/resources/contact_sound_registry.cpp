#include "contact_sound_registry.h"

namespace game::resources {

namespace {
using gc::material_kind;

// The same pair whichever way around the materials are given.
std::pair<material_kind, material_kind> make_ordered_pair(material_kind a, material_kind b) {
  return a < b ? std::pair{a, b} : std::pair{b, a};
}
} // namespace

void contact_sound_registry::initialize_hardcoded_sounds(er::assets<er::sound> &sounds) {
  const std::vector<sound_key> soft_hit = {
      sounds.load_asset("data/sounds/hit_soft_000.ogg"), sounds.load_asset("data/sounds/hit_soft_001.ogg"),
      sounds.load_asset("data/sounds/hit_soft_002.ogg"), sounds.load_asset("data/sounds/hit_soft_003.ogg"),
      sounds.load_asset("data/sounds/hit_soft_004.ogg"),
  };

  const std::vector<sound_key> metal_hit = {
      sounds.load_asset("data/sounds/hit_metal_000.ogg"), sounds.load_asset("data/sounds/hit_metal_001.ogg"),
      sounds.load_asset("data/sounds/hit_metal_002.ogg"), sounds.load_asset("data/sounds/hit_metal_003.ogg"),
      sounds.load_asset("data/sounds/hit_metal_004.ogg"),
  };

  const std::vector<sound_key> heavy_hit = {
      sounds.load_asset("data/sounds/hit_heavy_000.ogg"), sounds.load_asset("data/sounds/hit_heavy_001.ogg"),
      sounds.load_asset("data/sounds/hit_heavy_002.ogg"), sounds.load_asset("data/sounds/hit_heavy_003.ogg"),
      sounds.load_asset("data/sounds/hit_heavy_004.ogg"),
  };

  const std::vector<sound_key> collected = {
      sounds.load_asset("data/sounds/collect_000.ogg"), sounds.load_asset("data/sounds/collect_001.ogg"),
      sounds.load_asset("data/sounds/collect_002.ogg"), sounds.load_asset("data/sounds/collect_003.ogg"),
      sounds.load_asset("data/sounds/collect_004.ogg"),
  };

  set_sounds(material_kind::BALL, material_kind::WALL, soft_hit);
  set_sounds(material_kind::BALL, material_kind::PADDLE, metal_hit);
  set_sounds(material_kind::BALL, material_kind::GREEN_BLOCK, soft_hit);
  set_sounds(material_kind::BALL, material_kind::SILVER_BLOCK, metal_hit);
  set_sounds(material_kind::BALL, material_kind::GOLD_BLOCK, heavy_hit);
  set_sounds(material_kind::BALL, material_kind::METAL_BLOCK, metal_hit);
  set_sounds(material_kind::PADDLE, material_kind::COLLECTIBLE, collected);
  set_sounds(material_kind::PADDLE, material_kind::SHRAPNEL, collected);
}

std::span<const contact_sound_registry::sound_key> contact_sound_registry::get_sounds(material_kind a,
                                                                                      material_kind b) const {
  const auto it = sounds_.find(make_ordered_pair(a, b));
  if (it == sounds_.end()) {
    return {};
  }
  return it->second;
}

void contact_sound_registry::set_sounds(material_kind a, material_kind b, std::vector<sound_key> sounds) {
  sounds_[make_ordered_pair(a, b)] = std::move(sounds);
}

} // namespace game::resources
