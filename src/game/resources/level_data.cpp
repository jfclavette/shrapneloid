#include "level_data.h"

#include <cctype>
#include <format>
#include <optional>
#include <string_view>

#include "utils/parse.h"

namespace game::resources {

namespace {
std::optional<bool> parse_yes_or_no(std::string_view text) {
  if (text == "yes") {
    return true;
  }
  if (text == "no") {
    return false;
  }
  return std::nullopt;
}

// A field is a single line in the file, so its line breaks are written as "\n".
std::string parse_line_breaks(std::string text) {
  constexpr std::string_view written_line_break = "\\n";

  size_t position = text.find(written_line_break);
  while (position != std::string::npos) {
    text.replace(position, written_line_break.size(), "\n");
    position = text.find(written_line_break, position);
  }
  return text;
}
} // namespace

std::expected<level_data, std::string> load_level_data(const std::filesystem::path &path) {
  auto lines = utils::read_data_lines(path);
  if (!lines) {
    return std::unexpected(lines.error());
  }

  if (lines->size() < 6) {
    return std::unexpected("Level data file is missing required fields: " + path.string());
  }

  const auto invalid = [&](std::string_view field) {
    return std::unexpected(std::format("Invalid {} in level data file: {}", field, path.string()));
  };

  const auto width = utils::parse_size((*lines)[2]);
  if (!width) {
    return invalid("width");
  }
  const auto height = utils::parse_size((*lines)[3]);
  if (!height) {
    return invalid("height");
  }
  const auto has_second_paddle = parse_yes_or_no((*lines)[4]);
  if (!has_second_paddle) {
    return invalid("second paddle ('yes' or 'no')");
  }
  const auto top_offset = utils::parse_size((*lines)[5]);
  if (!top_offset) {
    return invalid("top offset");
  }

  std::vector<char> blocks;
  for (size_t i = 6; i < lines->size(); ++i) {
    for (const char c : (*lines)[i]) {
      if (std::isspace(static_cast<unsigned char>(c)) == 0) {
        blocks.push_back(c);
      }
    }
  }

  if (blocks.size() != *width * *height) {
    return std::unexpected("Level block data size does not match width*height in: " + path.string());
  }

  level_data data;
  data.name = (*lines)[0];
  data.description = parse_line_breaks((*lines)[1]);
  data.width = *width;
  data.height = *height;
  data.has_second_paddle = *has_second_paddle;
  data.top_offset = *top_offset;
  data.blocks = std::move(blocks);
  return data;
}

} // namespace game::resources
