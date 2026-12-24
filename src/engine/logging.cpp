#include "logging.h"

#include <chrono>
#include <cstdio>
#include <format>

namespace engine {

void write_log(std::string_view level, const std::source_location &location, std::string_view message) {
  const auto timestamp = std::chrono::floor<std::chrono::milliseconds>(std::chrono::system_clock::now());

  const auto line =
      std::format("[{:%T}] [{}] ({}:{}) {}\n", timestamp, level, location.file_name(), location.line(), message);

  // Not std::print(), which throws if it can't write. Release builds have no
  // console to write to on Windows.
  std::fputs(line.c_str(), stdout);
}

} // namespace engine
