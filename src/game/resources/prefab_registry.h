#pragma once

#include <algorithm>
#include <expected>
#include <functional>
#include <map>
#include <string>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>

#include "engine/resources/assets/texture.h"
#include "game/aliases.h"
#include "game/components/components.h"
#include "game/resources/configuration.h"
#include "game/resources/prefab_key.h"

namespace game::resources {

// Prefabs should come from data, but here we're going to manually populate
// them.
struct prefab {
  std::vector<component_variant> components;

  // Returns null if the prefab doesn't have the component.
  template <typename T> T *find() {
    const auto it =
        std::ranges::find_if(components, [](const auto &component) { return std::holds_alternative<T>(component); });
    return it != components.end() ? std::get_if<T>(&*it) : nullptr;
  }

  // Replaces the component, or adds it if the prefab doesn't have it.
  template <typename T> void set(T component) {
    if (auto *existing = find<T>()) {
      *existing = std::move(component);
    } else {
      components.emplace_back(std::move(component));
    }
  }
};

class prefab_registry {
public:
  // A copy of the prefab to customize and spawn, which is part of the level.
  std::expected<prefab, std::string> instantiate(std::string_view name) const;
  prefab instantiate(prefab_key key) const;

  void initialize_hardcoded_prefab_registry(const configuration &config, er::assets<er::texture> &textures);

private:
  prefab_key add_prefab(std::string name, prefab added) {
    const prefab_key key{.index = prefabs_.size()};
    name_to_key_.emplace(std::move(name), key);
    prefabs_.push_back(std::move(added));
    return key;
  }

  std::vector<prefab> prefabs_;
  std::map<std::string, prefab_key, std::less<>> name_to_key_; // Can be searched with a string_view.
};

} // namespace game::resources
