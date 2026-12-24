#pragma once

#include <tuple>
#include <type_traits>
#include <variant>

namespace utils {

template <typename Tuple>
using tuple_to_variant_t = decltype([]<typename... Ts>(std::type_identity<std::tuple<Ts...>>) {
  return std::type_identity<std::variant<Ts...>>{};
}(std::type_identity<Tuple>{}))::type;

} // namespace utils
