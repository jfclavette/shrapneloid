#pragma once

#include <tuple>
#include <utility>

namespace utils {

// Joins several tuple types into one.
template <typename... Tuples> using concat_t = decltype(std::tuple_cat(std::declval<Tuples>()...));

} // namespace utils
