#include <catch2/catch_test_macros.hpp>

#include "test_world.h"

TEST_CASE("The null entity is not alive", "[world]") {
  test_world world;
  CHECK_FALSE(world.is_alive(engine::null_entity));

  create_entity(world);
  CHECK_FALSE(world.is_alive(engine::null_entity));
}

TEST_CASE("Reserved entities are alive once they're created", "[world]") {
  test_world world;
  const auto a = world.reserve_entity();
  const auto b = world.reserve_entity();

  CHECK(a != b);
  CHECK_FALSE(world.is_alive(a));
  CHECK_FALSE(world.is_alive(b));

  world.create_reserved_entities();
  CHECK(world.is_alive(a));
  CHECK(world.is_alive(b));
}

// This test isn't great because it relies on behavior of the internal storage
// that makes it so the entities are reused immediately. That's not
// necessarily true of all storage strategies. Better than nothing though.
TEST_CASE("Reserved entities that reuse an index aren't alive early", "[world][weak]") {
  test_world world;
  const auto old_entity = create_entity(world);
  world.destroy_entity(old_entity);

  const auto new_entity = world.reserve_entity();
  REQUIRE(new_entity.index == old_entity.index);
  world.add_component<non_copyable_or_default_constructable>(new_entity, 1);
  CHECK_FALSE(world.is_alive(new_entity));
  CHECK_FALSE(world.is_alive(old_entity));

  world.create_reserved_entities();
  CHECK(world.is_alive(new_entity));
  CHECK_FALSE(world.is_alive(old_entity));
  CHECK_FALSE(test_view(world).has<non_copyable_or_default_constructable>(new_entity));
}

TEST_CASE("Creating reserved entities twice doesn't create more", "[world]") {
  test_world world;
  const auto a = create_entity(world);
  world.create_reserved_entities();
  const auto b = create_entity(world);

  CHECK(b.index == a.index + 1);
}

TEST_CASE("A reused entity stays alive when others are created", "[world]") {
  test_world world;
  world.destroy_entity(create_entity(world));
  const auto reused = create_entity(world);

  create_entity(world);
  CHECK(world.is_alive(reused));
}

TEST_CASE("Destroying an entity only affects that entity", "[world]") {
  test_world world;
  const auto destroyed = create_entity(world);
  const auto kept = create_entity(world);
  world.add_component<non_copyable_or_default_constructable>(destroyed, 1);
  world.add_component<non_copyable_or_default_constructable>(kept, 2);

  world.destroy_entity(destroyed);

  const test_view view(world);
  CHECK_FALSE(world.is_alive(destroyed));
  CHECK_FALSE(view.has<non_copyable_or_default_constructable>(destroyed));
  CHECK(world.is_alive(kept));
  REQUIRE(view.has<non_copyable_or_default_constructable>(kept));
  CHECK(view.get<non_copyable_or_default_constructable>(kept).value == 2);
}

TEST_CASE("A reused index gets a new handle and no old components", "[world]") {
  test_world world;
  const auto old_entity = create_entity(world);
  world.add_component<non_copyable_or_default_constructable>(old_entity, 1);
  world.destroy_entity(old_entity);

  const auto new_entity = create_entity(world);

  REQUIRE(new_entity.index == old_entity.index);
  CHECK(new_entity != old_entity);
  CHECK(world.is_alive(new_entity));
  CHECK_FALSE(world.is_alive(old_entity));
  CHECK_FALSE(test_view(world).has<non_copyable_or_default_constructable>(new_entity));
}

TEST_CASE("Old handles can't change the entity that reused their index", "[world]") {
  test_world world;
  const auto old_entity = create_entity(world);
  world.destroy_entity(old_entity);
  const auto new_entity = create_entity(world);
  REQUIRE(new_entity.index == old_entity.index);
  world.add_component<non_copyable_or_default_constructable>(new_entity, 5);

  world.add_component<non_copyable_or_default_constructable>(old_entity, 1);
  world.remove_component<non_copyable_or_default_constructable>(old_entity);
  world.destroy_entity(old_entity);

  const test_view view(world);
  CHECK(world.is_alive(new_entity));
  REQUIRE(view.has<non_copyable_or_default_constructable>(new_entity));
  CHECK(view.get<non_copyable_or_default_constructable>(new_entity).value == 5);
}

TEST_CASE("Destroying an entity twice only frees its index once", "[world]") {
  test_world world;
  const auto e = create_entity(world);
  world.destroy_entity(e);
  world.destroy_entity(e);

  const auto a = create_entity(world);
  const auto b = create_entity(world);
  CHECK(a.index != b.index);
}

TEST_CASE("Adding a component that's already there replaces it", "[world]") {
  test_world world;
  const auto e = create_entity(world);
  world.add_component<position>(e, 1, 2);
  world.add_component<position>(e, position{.x = 3, .y = 4});

  const auto &p = test_view(world).get<position>(e);
  CHECK(p.x == 3);
  CHECK(p.y == 4);
}

TEST_CASE("Removing a component leaves the others", "[world]") {
  test_world world;
  const auto e = create_entity(world);
  world.add_component<position>(e);
  world.add_component<non_copyable_or_default_constructable>(e, 1);

  world.remove_component<position>(e);
  world.remove_component<no_data>(e); // Was never there.

  const test_view view(world);
  CHECK_FALSE(view.has<position>(e));
  CHECK(view.has<non_copyable_or_default_constructable>(e));
  CHECK(world.is_alive(e));
}

TEST_CASE("Components can't be added before the entity is created", "[world]") {
  test_world world;
  const auto e = world.reserve_entity();
  world.add_component<non_copyable_or_default_constructable>(e, 1);

  world.create_reserved_entities();
  CHECK_FALSE(test_view(world).has<non_copyable_or_default_constructable>(e));
}
