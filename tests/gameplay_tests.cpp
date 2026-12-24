#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <cmath>
#include <utility>
#include <vector>

#include "game/collision_layers.h"
#include "game/engine_definition.h"
#include "game/systems/gameplay/collectibles.h"
#include "game/systems/gameplay/collisions.h"
#include "game/systems/gameplay/damage.h"
#include "game/systems/gameplay/lifetime.h"
#include "game/systems/gameplay/progress.h"
#include "game/systems/gameplay/resting.h"
#include "game/systems/gameplay/side_panel.h"

using Catch::Approx;

namespace game {

// Context setup.
namespace {
// Engine stub that provides world/resources and processes entity creation commands.
class headless_engine {
public:
  resource_container resources;
  command_queue commands{world_};
  world_view view{world_};

  engine::entity spawn(std::vector<component_variant> components) {
    const auto e = commands.spawn_entity(std::move(components));
    apply_commands();
    return e;
  }

  // Runs a system, then applies the commands that it queued.
  template <typename System> void run(System system) {
    system(view, resources, commands);
    apply_commands();
  }

  void apply_commands() { engine::commands::process_commands(*this, commands); }

  // What process_commands() needs.
  engine_definition::world &world() { return world_; }
  er::music_player &music_player() { return resources.get<er::music_player>(); }
  void play_sound(er::asset_key<er::sound> /*sound*/) {}
  void set_exit_requested() {}

private:
  engine_definition::world world_;
};

constexpr float paddle_max_angle = 1.0F;

// Paddle mock, facing up. The main part that makes it a "paddle" here is the horizontal deflector.
engine::entity spawn_paddle(headless_engine &game, Vector2 position) {
  return game.spawn({
      ec::position{position},
      ec::velocity{},
      ec::collider{.half_extents = {50.0F, 10.0F}, .layer = collision_layers::deflectors},
      gc::horizontal_deflector{.facing = -1.0F, .max_angle = paddle_max_angle},
      gc::collector{},
      gc::player_controlled{},
      gc::falls_on_death{.hop_speed = 100.0F, .gravity = 100.0F},
  });
}

// Ball mock.
engine::entity spawn_ball(headless_engine &game, Vector2 position, Vector2 velocity) {
  return game.spawn({
      ec::position{position},
      ec::velocity{velocity},
      ec::collider{.half_extents = {5.0F, 5.0F}},
      gc::bounces{},
      gc::deals_damage{.amount = 1},
      gc::splittable{},
      gc::keep_alive{},
  });
}

float speed_of(Vector2 velocity) { return std::hypot(velocity.x, velocity.y); }
} // namespace

TEST_CASE("A ball bounces off a wall", "[gameplay]") {
  headless_engine game;
  const auto wall = game.spawn({
      ec::position{{0.0F, 100.0F}},
      ec::collider{.half_extents = {10.0F, 100.0F}, .layer = collision_layers::walls},
  });

  const auto ball = spawn_ball(game, {12.0F, 100.0F}, {-200.0F, 50.0F});

  game.run(bounce_off_surfaces);

  const auto velocity = game.view.get<ec::velocity>(ball).value;

  // Check that the X velocity has flipped.
  CHECK(velocity.x == Approx(200.0F));
  CHECK(velocity.y == Approx(50.0F));

  // Check that the ball was pushed out the wall.
  CHECK(game.view.get<ec::position>(ball).value.x == Approx(15.0F));

  const auto &hits = game.resources.get<gr::hits>();
  REQUIRE(hits.size() == 1);
  CHECK(hits[0].mover == ball);
  CHECK(hits[0].target == wall);
}

TEST_CASE("A ball bounces off a block", "[gameplay]") {
  headless_engine game;
  const auto block = game.spawn({
      ec::position{{100.0F, 100.0F}},
      ec::collider{.half_extents = {40.0F, 20.0F}, .layer = collision_layers::blocks},
  });

  // Coming from below.
  const auto ball = spawn_ball(game, {100.0F, 122.0F}, {50.0F, -200.0F});

  game.run(bounce_off_surfaces);

  const auto velocity = game.view.get<ec::velocity>(ball).value;

  // Check that the Y velocity has flipped.
  CHECK(velocity.x == Approx(50.0F));
  CHECK(velocity.y == Approx(200.0F));

  // Check that the ball was pushed out of the block.
  CHECK(game.view.get<ec::position>(ball).value.y == Approx(125.0F));

  const auto &hits = game.resources.get<gr::hits>();
  REQUIRE(hits.size() == 1);
  CHECK(hits[0].mover == ball);
  CHECK(hits[0].target == block);
}

TEST_CASE("The paddle aims the ball by where it was hit", "[gameplay]") {
  headless_engine game;
  spawn_paddle(game, {500.0F, 1000.0F});

  SECTION("Straight up from the center") {
    const auto ball = spawn_ball(game, {500.0F, 988.0F}, {60.0F, 80.0F});
    game.run(bounce_off_deflectors);

    const auto velocity = game.view.get<ec::velocity>(ball).value;
    CHECK(velocity.x == Approx(0.0F).margin(0.001));
    CHECK(velocity.y == Approx(-100.0F));
  }

  SECTION("At the maximum angle from the right edge") {
    const auto ball = spawn_ball(game, {550.0F, 988.0F}, {-60.0F, 80.0F});
    game.run(bounce_off_deflectors);

    const auto velocity = game.view.get<ec::velocity>(ball).value;
    CHECK(velocity.x == Approx(100.0F * std::sin(paddle_max_angle)));
    CHECK(velocity.y == Approx(-100.0F * std::cos(paddle_max_angle)));
  }

  SECTION("Not at all when the ball is already leaving") {
    const auto ball = spawn_ball(game, {550.0F, 988.0F}, {-60.0F, -80.0F});
    game.run(bounce_off_deflectors);

    const auto velocity = game.view.get<ec::velocity>(ball).value;
    CHECK(velocity.x == Approx(-60.0F));
    CHECK(velocity.y == Approx(-80.0F));
    CHECK(game.resources.get<gr::hits>().empty());
  }
}

TEST_CASE("A block breaks once it has no health left", "[gameplay]") {
  headless_engine game;
  const auto ball = spawn_ball(game, {100.0F, 100.0F}, {0.0F, -100.0F});
  const auto block = game.spawn({gc::health{2}});

  // Inject a hit.
  game.resources.get<gr::hits>() = {{.mover = ball, .target = block}};

  game.run(damage_on_hit);
  game.run(destroy_broken_entities);
  REQUIRE(game.world().is_alive(block));
  CHECK(game.view.get<gc::health>(block).value == 1);

  game.run(damage_on_hit);
  game.run(destroy_broken_entities);
  CHECK_FALSE(game.world().is_alive(block));
}

TEST_CASE("Only collectibles that touch the paddle are collected", "[gameplay]") {
  headless_engine game;
  spawn_paddle(game, {500.0F, 1000.0F});

  const auto spawn_collectible = [&game](Vector2 position) {
    return game.spawn({
        ec::position{position},
        ec::collider{.half_extents = {5.0F, 5.0F}},
        gc::collectible{},
        gc::score_value{.points = 10},
        gc::adds_lives{.count = 1},
    });
  };
  const auto caught = spawn_collectible({520.0F, 990.0F});
  const auto missed = spawn_collectible({700.0F, 990.0F});

  game.run(detect_collected);
  game.run(apply_added_lives);
  game.run(score_collected);
  game.run(destroy_collected);

  CHECK(game.resources.get<gr::player>().score == 10);
  CHECK(game.resources.get<gr::player>().lives == 1);
  CHECK_FALSE(game.world().is_alive(caught));
  CHECK(game.world().is_alive(missed));
}

TEST_CASE("A sticky paddle holds the ball and carries it along", "[gameplay]") {
  headless_engine game;
  const auto paddle = spawn_paddle(game, {500.0F, 1000.0F});
  const auto ball = spawn_ball(game, {520.0F, 988.0F}, {0.0F, 100.0F});
  game.world().add_component<gc::sticky>(paddle);

  game.run(bounce_off_deflectors);
  game.run(catch_on_hit);

  REQUIRE(game.view.has<gc::attached_to>(ball));
  CHECK(speed_of(game.view.get<ec::velocity>(ball).value) == 0.0F);
  // It leaves as fast as it came.
  CHECK(game.view.get<gc::launchable>(ball).speed == Approx(100.0F));

  game.view.get<ec::position>(paddle).value.x = 600.0F;
  game.run(follow_targets);

  const auto position = game.view.get<ec::position>(ball).value;
  CHECK(position.x == Approx(620.0F));
  CHECK(position.y == Approx(985.0F)); // Right on top of the paddle.
}

TEST_CASE("Resizing the paddle stays within its limits", "[gameplay]") {
  headless_engine game;
  const er::asset_key<er::texture> unused_texture(0);
  const auto paddle = game.spawn({
      ec::horizontal_three_sliced_sprite{
          .left = unused_texture, .center = unused_texture, .right = unused_texture, .width = 100.0F},
      ec::collider{.half_extents = {50.0F, 10.0F}},
      gc::collector{},
      gc::horizontally_resizable{.min_width = 80.0F, .max_width = 150.0F},
  });
  const auto collectible = game.spawn({gc::collectible{}, gc::resizes_collector{}});
  game.resources.get<gr::hits>() = {{.mover = collectible, .target = paddle}};

  auto &width_change = game.view.get<gc::resizes_collector>(collectible).width_change;
  const auto &sprite = game.view.get<ec::horizontal_three_sliced_sprite>(paddle);
  const auto &collider = game.view.get<ec::collider>(paddle);

  width_change = 20.0F;
  game.run(apply_resizing);
  CHECK(sprite.width == Approx(120.0F));
  CHECK(collider.half_extents.x == Approx(60.0F));

  width_change = 1000.0F;
  game.run(apply_resizing);
  CHECK(sprite.width == Approx(150.0F));
  CHECK(collider.half_extents.x == Approx(75.0F));

  width_change = -1000.0F;
  game.run(apply_resizing);
  CHECK(sprite.width == Approx(80.0F));
  CHECK(collider.half_extents.x == Approx(40.0F));
}

TEST_CASE("Splitting a ball adds copies that move at the same speed", "[gameplay]") {
  headless_engine game;
  spawn_ball(game, {100.0F, 200.0F}, {30.0F, 40.0F});

  const auto collector = game.spawn({gc::collector{}});
  const auto collectible =
      game.spawn({gc::collectible{}, gc::splits{.copy_count = 2, .min_angle = 0.25F, .max_angle = 0.75F}});
  game.resources.get<gr::hits>() = {{.mover = collectible, .target = collector}};
  game.run(apply_splitting);

  int ball_count = 0;
  for (auto [e, keep_alive, position, velocity] : game.view.query<gc::keep_alive, ec::position, ec::velocity>()) {
    ++ball_count;
    CHECK(position.value.x == Approx(100.0F));
    CHECK(position.value.y == Approx(200.0F));
    CHECK(speed_of(velocity.value) == Approx(50.0F));
  }
  CHECK(ball_count == 3);
}

TEST_CASE("A life is lost once the last ball leaves the playing field", "[gameplay]") {
  headless_engine game;
  auto &player = game.resources.get<gr::player>();
  player.lives = 3;

  const auto bottom = static_cast<float>(game.resources.get<gr::configuration>().playing_field_height);
  const auto paddle = spawn_paddle(game, {500.0F, bottom - 50.0F});
  const auto lost_ball = spawn_ball(game, {100.0F, bottom + 10.0F}, {0.0F, 100.0F});
  const auto last_ball = spawn_ball(game, {200.0F, 500.0F}, {0.0F, 100.0F});

  game.run(destroy_out_of_bounds_entities);
  game.run(check_death);
  CHECK_FALSE(game.world().is_alive(lost_ball));
  REQUIRE(game.world().is_alive(last_ball));
  CHECK(player.lives == 3);

  game.view.get<ec::position>(last_ball).value.y = bottom + 10.0F;
  game.run(destroy_out_of_bounds_entities);
  game.run(check_death);
  CHECK(player.lives == 2);
  CHECK_FALSE(game.view.has<gc::player_controlled>(paddle));

  // The paddle is still falling, which doesn't cost another life.
  game.run(check_death);
  CHECK(player.lives == 2);
}

TEST_CASE("The side panel shows the player's current stats", "[gameplay]") {
  headless_engine game;
  game.resources.get<gr::player>() = {.lives = 2, .score = 150, .play_seconds = 65.5};
  const ec::text empty_text{.font = er::asset_key<er::font>(0), .content = ""};

  const auto lives = game.spawn({empty_text, gc::player_stat_label{gc::player_stat::LIVES}});
  const auto score = game.spawn({empty_text, gc::player_stat_label{gc::player_stat::SCORE}});
  const auto time = game.spawn({empty_text, gc::player_stat_label{gc::player_stat::PLAY_TIME}});

  game.run(update_side_panel);
  CHECK(game.view.get<ec::text>(lives).content == "Lives: 2");
  CHECK(game.view.get<ec::text>(score).content == "Score: 150");
  CHECK(game.view.get<ec::text>(time).content == "Time: 1:05");
}

} // namespace game
