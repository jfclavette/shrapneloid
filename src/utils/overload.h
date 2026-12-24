#pragma once

namespace utils {

// See https://www.cppstories.com/2019/02/2lines3featuresoverload.html/

template <typename... Ts> struct overload : Ts... {
  using Ts::operator()...;
};

} // namespace utils
