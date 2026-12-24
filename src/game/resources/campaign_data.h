#pragma once

#include <expected>
#include <filesystem>
#include <string>
#include <vector>

#include "level_data.h"

namespace game::resources {

struct campaign_data {
  std::string name;
  std::string description;

  std::vector<std::filesystem::path> level_files;

  std::expected<level_data, std::string> load_currently_selected_level();

  // Whether there is a level after the currently selected one.
  bool has_next_level() const;

  size_t current_level_index = 0;
};

std::expected<campaign_data, std::string> load_campaign_data(const std::filesystem::path &path);

} // namespace game::resources
