#pragma once

#include <filesystem>
#include <raylib.h>
#include <string>
#include <tuple>
#include <utility>

namespace engine::resources {

// Owns a raylib handle. Raylib ignores unloading an empty handle, so that's
// what a moved-from asset holds. Load takes the path, then the options if any.
template <typename Handle, auto Load, void (*Unload)(Handle), typename... Options> class raylib_asset {
public:
  // What tells apart the assets of this type.
  using source = std::tuple<std::filesystem::path, Options...>;

  static raylib_asset load(const std::filesystem::path &path, Options... options) {
    // Native paths are made of wide characters on Windows.
    const std::string narrow_path = path.string();
    return raylib_asset(Load(narrow_path.c_str(), options...));
  }

  ~raylib_asset() { Unload(handle_); }

  raylib_asset(const raylib_asset &) = delete;
  raylib_asset &operator=(const raylib_asset &) = delete;

  raylib_asset(raylib_asset &&other) noexcept : handle_(std::exchange(other.handle_, {})) {}

  raylib_asset &operator=(raylib_asset &&other) noexcept {
    std::swap(handle_, other.handle_);
    return *this;
  }

  const Handle &internal() const { return handle_; }

private:
  explicit raylib_asset(Handle handle) noexcept : handle_(handle) {}
  Handle handle_;
};

} // namespace engine::resources
