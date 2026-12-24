#pragma once

#include <filesystem>
#include <map>
#include <vector>

namespace engine::resources {

// Paths/key loaded status are unique to an asset type so we could load
// different asset types from the same file, each with their own key.
// They'd read the file twice for now though. We could introduce a cache
// for some file types if that becomes useful.

// Note: asset instances are created no matter what. If they fail to load, it is
// their job to represent that internally however they wish. We might impose
// more structure on that later.

// TODO: Support unloading assets.

template <typename Asset> class assets;

template <typename Asset> struct asset_key {
  asset_key(size_t index) : index_(index) {}
  bool operator==(const asset_key &) const = default;

private:
  friend assets<Asset>;
  size_t index_;
};

template <typename Asset> class assets {
public:
  using key = asset_key<Asset>;

  // Some types of assets have options, like the size of a font. Loading the same
  // file with other options makes another asset.
  template <typename... Options> key load_asset(const std::filesystem::path &path, Options... options) {
    const auto full_path = std::filesystem::absolute(path);
    const typename Asset::source source(full_path, options...);
    auto k = keys_for_source_.find(source);
    if (k != keys_for_source_.end()) {
      return k->second;
    }

    auto added = key(assets_.size());
    assets_.push_back(Asset::load(full_path, options...));
    keys_for_source_.emplace(source, added);
    return added;
  }

  const Asset &get(key asset) const { return assets_[asset.index_]; }

private:
  std::map<typename Asset::source, key> keys_for_source_;
  std::vector<Asset> assets_;
};
} // namespace engine::resources
