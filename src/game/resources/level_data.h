#pragma once

#include <cstddef>
#include <expected>
#include <filesystem>
#include <string>
#include <vector>

namespace game::resources {

struct level_data {
  std::string name;
  std::string description;

  size_t height = 0;
  size_t width = 0;
  bool has_second_paddle = false; // At the top, facing down.
  size_t top_offset = 0;          // Block rows to skip above the first row of blocks.

  constexpr char get_data_at(size_t x, size_t y) const { return blocks[(y * width) + x]; }

  std::vector<char> blocks;
};

std::expected<level_data, std::string> load_level_data(const std::filesystem::path &path);

} // namespace game::resources
