#pragma once

#include <expected>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

namespace utils {

// Reads a text file and returns all of its meaningful lines. Whitespace-only
// lines and lines whose first non-whitespace character starts with "//" are
// ignored. Any failure (missing file, read error) is returned as an error
// string; no exceptions are used for control flow.
std::expected<std::vector<std::string>, std::string> read_data_lines(const std::filesystem::path &path);

// Parses a decimal number. Returns nothing if the text is anything else, or if
// it's out of range.
std::optional<size_t> parse_size(const std::string &text);

} // namespace utils
