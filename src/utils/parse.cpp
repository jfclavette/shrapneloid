#include "parse.h"

#include <charconv>
#include <fstream>
#include <system_error>

namespace utils {

namespace {

bool is_ignorable_line(const std::string &line) {
  auto first_non_space = line.find_first_not_of(" \t\r\n\v\f");
  if (first_non_space == std::string::npos) {
    return true;
  }
  return line.compare(first_non_space, 2, "//") == 0;
}

} // namespace

std::expected<std::vector<std::string>, std::string> read_data_lines(const std::filesystem::path &path) {
  std::ifstream file(path);
  if (!file.is_open()) {
    return std::unexpected("Could not open file: " + path.string());
  }

  std::vector<std::string> lines;
  std::string line;
  while (std::getline(file, line)) {
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    if (is_ignorable_line(line)) {
      continue;
    }
    lines.push_back(std::move(line));
  }

  if (file.bad()) {
    return std::unexpected("Error while reading file: " + path.string());
  }

  return lines;
}

std::optional<size_t> parse_size(const std::string &text) {
  size_t result = 0;
  const char *end = text.data() + text.size();
  const auto [parsed_end, error] = std::from_chars(text.data(), end, result);
  if (error != std::errc{} || parsed_end != end) {
    return std::nullopt;
  }
  return result;
}

} // namespace utils
