#pragma once

#include <tuple>
#include <type_traits>

#include "engine/world.h"

struct position {
  int x = 0;
  int y = 0;
};

struct non_copyable_or_default_constructable {
  int value = 0;

  explicit non_copyable_or_default_constructable(int initial_value) : value(initial_value) {}

  non_copyable_or_default_constructable(const non_copyable_or_default_constructable &) = delete;
  non_copyable_or_default_constructable &operator=(const non_copyable_or_default_constructable &) = delete;

  non_copyable_or_default_constructable(non_copyable_or_default_constructable &&) = default;
  non_copyable_or_default_constructable &operator=(non_copyable_or_default_constructable &&) = default;
};

struct no_data {};

static_assert(!std::is_copy_constructible_v<non_copyable_or_default_constructable>);
static_assert(!std::is_default_constructible_v<non_copyable_or_default_constructable>);

using test_components = std::tuple<position, non_copyable_or_default_constructable, no_data>;
using test_world = engine::world<test_components>;
using test_view = engine::component_view<test_components>;

inline engine::entity create_entity(test_world &world) {
  const auto e = world.reserve_entity();
  world.create_reserved_entities();
  return e;
}
