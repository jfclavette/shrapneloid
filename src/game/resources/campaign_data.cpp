#include "campaign_data.h"

#include "utils/parse.h"

namespace game::resources {

std::expected<campaign_data, std::string> load_campaign_data(const std::filesystem::path &path) {
  auto lines = utils::read_data_lines(path);
  if (!lines) {
    return std::unexpected(lines.error());
  }

  if (lines->size() < 3) {
    return std::unexpected("Campaign data file is missing required fields: " + path.string());
  }

  campaign_data data;
  data.name = (*lines)[0];
  data.description = (*lines)[1];

  const std::filesystem::path levels_root = (*lines)[2];
  data.level_files.reserve(lines->size() - 3);
  for (size_t i = 3; i < lines->size(); ++i) {
    data.level_files.push_back(levels_root / std::filesystem::path((*lines)[i]));
  }

  return data;
}

std::expected<level_data, std::string> campaign_data::load_currently_selected_level() {
  if (current_level_index >= level_files.size()) {
    return std::unexpected("Trying to load a level index greater than the "
                           "number of levels in the campaign.");
  }
  return load_level_data(level_files[current_level_index]);
}

bool campaign_data::has_next_level() const { return current_level_index + 1 < level_files.size(); }

} // namespace game::resources
