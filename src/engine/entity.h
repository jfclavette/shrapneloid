#pragma once

#include <cstdint>
#include <limits>

namespace engine {

// A handle to an entity. The generation tells it apart from earlier entities
// that used the same index.
struct entity {
  uint32_t index = std::numeric_limits<uint32_t>::max();
  uint32_t generation = std::numeric_limits<uint32_t>::max();

  bool operator==(const entity &) const = default;
};

inline constexpr entity null_entity{};

} // namespace engine
