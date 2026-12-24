#pragma once

#include <concepts>
#include <format>
#include <source_location>
#include <string_view>
#include <type_traits>
#include <utility>

namespace engine {

// A format string that also captures where the log call was made. The location
// can't be a default argument of the log functions, because those take a
// variable number of arguments.
template <typename... Args> struct format_with_location {
  std::format_string<Args...> format;
  std::source_location location;

  template <typename T>
    requires std::convertible_to<const T &, std::string_view>
  consteval format_with_location(const T &text, std::source_location loc = std::source_location::current())
      : format(text), location(loc) {}
};

void write_log(std::string_view level, const std::source_location &location, std::string_view message);

template <typename... Args> void log_info(format_with_location<std::type_identity_t<Args>...> format, Args &&...args) {
  write_log("INFO", format.location, std::format(format.format, std::forward<Args>(args)...));
}

template <typename... Args>
void log_warning(format_with_location<std::type_identity_t<Args>...> format, Args &&...args) {
  write_log("WARNING", format.location, std::format(format.format, std::forward<Args>(args)...));
}

template <typename... Args> void log_error(format_with_location<std::type_identity_t<Args>...> format, Args &&...args) {
  write_log("ERROR", format.location, std::format(format.format, std::forward<Args>(args)...));
}

} // namespace engine
