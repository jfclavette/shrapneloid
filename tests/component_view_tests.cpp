#include <catch2/catch_test_macros.hpp>

#include <tuple>
#include <variant>
#include <vector>

#include "test_world.h"

namespace {
// The entities that have all the given components, in the order of the query.
template <typename... Ts, typename View> std::vector<engine::entity> find_entities(const View &view) {
  std::vector<engine::entity> entities;
  for (const auto &result : view.template query<Ts...>()) {
    entities.push_back(std::get<0>(result));
  }
  return entities;
}

using entities = std::vector<engine::entity>;
} // namespace

TEST_CASE("has and try_get tell whether a component is there", "[view]") {
  test_world world;
  const test_view view(world);
  const auto e = create_entity(world);
  world.add_component<non_copyable_or_default_constructable>(e, 3);

  CHECK(view.has<non_copyable_or_default_constructable>(e));
  REQUIRE(view.try_get<non_copyable_or_default_constructable>(e) != nullptr);
  CHECK(view.try_get<non_copyable_or_default_constructable>(e)->value == 3);

  CHECK_FALSE(view.has<position>(e));
  CHECK(view.try_get<position>(e) == nullptr);
}

TEST_CASE("Entities that don't exist have no components", "[view]") {
  test_world world;
  const test_view view(world);
  const auto destroyed = create_entity(world);
  world.add_component<non_copyable_or_default_constructable>(destroyed, 1);
  world.destroy_entity(destroyed);
  const auto reserved = world.reserve_entity();

  for (const auto e : {engine::null_entity, destroyed, reserved}) {
    CHECK_FALSE(view.has<non_copyable_or_default_constructable>(e));
    CHECK(view.try_get<non_copyable_or_default_constructable>(e) == nullptr);
  }
}

TEST_CASE("Old handles don't find the components of a reused index", "[view]") {
  test_world world;
  const test_view view(world);
  const auto old_entity = create_entity(world);
  world.destroy_entity(old_entity);
  const auto new_entity = create_entity(world);
  REQUIRE(new_entity.index == old_entity.index);
  world.add_component<non_copyable_or_default_constructable>(new_entity, 1);

  CHECK(view.has<non_copyable_or_default_constructable>(new_entity));
  CHECK_FALSE(view.has<non_copyable_or_default_constructable>(old_entity));
  CHECK(view.try_get<non_copyable_or_default_constructable>(old_entity) == nullptr);
}

TEST_CASE("Changes made through a view are kept", "[view]") {
  test_world world;
  const auto e = create_entity(world);
  world.add_component<non_copyable_or_default_constructable>(e, 1);
  const test_view view(world);

  view.get<non_copyable_or_default_constructable>(e).value = 2;
  CHECK(view.get<non_copyable_or_default_constructable>(e).value == 2);

  view.try_get<non_copyable_or_default_constructable>(e)->value = 3;
  CHECK(view.get<non_copyable_or_default_constructable>(e).value == 3);

  for (auto [queried, hp] : view.query<non_copyable_or_default_constructable>()) {
    hp.value = 4;
  }
  CHECK(test_view(world).get<non_copyable_or_default_constructable>(e).value == 4);
}

TEST_CASE("A query finds the entities that have all the components", "[view]") {
  test_world world;
  const test_view view(world);
  const auto both = create_entity(world);
  const auto only_position = create_entity(world);
  const auto only_non_copyable = create_entity(world);
  const auto neither = create_entity(world);
  world.add_component<position>(both);
  world.add_component<non_copyable_or_default_constructable>(both, 1);
  world.add_component<position>(only_position);
  world.add_component<non_copyable_or_default_constructable>(only_non_copyable, 1);
  world.add_component<no_data>(neither);

  CHECK(find_entities<position>(view) == entities{both, only_position});
  CHECK(find_entities<non_copyable_or_default_constructable>(view) == entities{both, only_non_copyable});
  CHECK(find_entities<position, non_copyable_or_default_constructable>(view) == entities{both});
  CHECK(find_entities<position, non_copyable_or_default_constructable, no_data>(view).empty());
}

TEST_CASE("A query returns each entity's own components", "[view]") {
  test_world world;
  const test_view view(world);
  for (int i = 0; i < 3; ++i) {
    const auto e = create_entity(world);
    world.add_component<position>(e, i, i * 10);
    world.add_component<non_copyable_or_default_constructable>(e, i * 100);
  }

  int count = 0;
  for (auto [e, hp, p] : view.query<non_copyable_or_default_constructable, position>()) {
    CHECK(&hp == &view.get<non_copyable_or_default_constructable>(e));
    CHECK(&p == &view.get<position>(e));
    CHECK(p.x == count);
    CHECK(p.y == count * 10);
    CHECK(hp.value == count * 100);
    ++count;
  }
  CHECK(count == 3);
}

TEST_CASE("A query on an empty world finds nothing", "[view]") {
  test_world world;
  CHECK(find_entities<position>(test_view(world)).empty());
}

TEST_CASE("A query skips destroyed entities and uses current handles", "[view]") {
  test_world world;
  const test_view view(world);
  const auto first = create_entity(world);
  const auto second = create_entity(world);
  world.add_component<non_copyable_or_default_constructable>(first, 1);
  world.add_component<non_copyable_or_default_constructable>(second, 1);

  world.destroy_entity(first);
  CHECK(find_entities<non_copyable_or_default_constructable>(view) == entities{second});

  const auto reused = create_entity(world);
  REQUIRE(reused.index == first.index);
  world.add_component<non_copyable_or_default_constructable>(reused, 1);
  CHECK(find_entities<non_copyable_or_default_constructable>(view) == entities{reused, second});
}

TEST_CASE("Reserving entities is safe during a query", "[view]") {
  test_world world;
  const test_view view(world);
  world.add_component<non_copyable_or_default_constructable>(create_entity(world), 1);
  world.add_component<non_copyable_or_default_constructable>(create_entity(world), 2);

  int sum = 0;
  entities reserved;
  for (auto [e, hp] : view.query<non_copyable_or_default_constructable>()) {
    reserved.push_back(world.reserve_entity());
    sum += hp.value;
  }
  CHECK(sum == 3);

  world.create_reserved_entities();
  REQUIRE(reserved.size() == 2);
  CHECK(reserved[0] != reserved[1]);
  CHECK(world.is_alive(reserved[0]));
  CHECK(world.is_alive(reserved[1]));
}

TEST_CASE("A view sees entities created after it", "[view]") {
  test_world world;
  const test_view view(world);
  for (int i = 0; i < 100; ++i) { // Enough for the storage to be reallocated.
    world.add_component<non_copyable_or_default_constructable>(create_entity(world), i);
  }

  const auto found = find_entities<non_copyable_or_default_constructable>(view);
  REQUIRE(found.size() == 100);
  CHECK(view.get<non_copyable_or_default_constructable>(found.front()).value == 0);
  CHECK(view.get<non_copyable_or_default_constructable>(found.back()).value == 99);
}

TEST_CASE("copy_components copies everything an entity is made of", "[view]") {
  // It only works when all the components can be copied.
  using copyable_components = std::tuple<position, no_data>;
  engine::world<copyable_components> world;
  const engine::component_view<copyable_components> view(world);
  const auto e = world.reserve_entity();
  world.create_reserved_entities();
  world.add_component<position>(e, 3, 4);
  world.add_component<no_data>(e);

  const auto copies = view.copy_components(e);
  REQUIRE(copies.size() == 2);
  REQUIRE(std::holds_alternative<position>(copies[0]));
  CHECK(std::holds_alternative<no_data>(copies[1]));

  // They're separate from the original.
  view.get<position>(e).x = 7;
  CHECK(std::get<position>(copies[0]).x == 3);

  world.destroy_entity(e);
  CHECK(view.copy_components(e).empty());
}

TEST_CASE("A view over fewer components shares the same data", "[view]") {
  using non_copyable_view = engine::component_view<std::tuple<non_copyable_or_default_constructable>>;

  test_world world;
  const auto e = create_entity(world);
  world.add_component<position>(e);
  world.add_component<non_copyable_or_default_constructable>(e, 1);

  const test_view full_view(world);
  const non_copyable_view converted = full_view;
  const non_copyable_view direct(world);

  converted.get<non_copyable_or_default_constructable>(e).value = 7;
  CHECK(full_view.get<non_copyable_or_default_constructable>(e).value == 7);
  CHECK(direct.get<non_copyable_or_default_constructable>(e).value == 7);
  CHECK(find_entities<non_copyable_or_default_constructable>(converted) == entities{e});
}
