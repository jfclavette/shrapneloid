#include "prefab_registry.h"
#include "engine/components/position.h"
#include "game/collision_layers.h"
#include "game/components/components.h"
#include "game/rendering_layers.h"

#include <format>
#include <raylib.h>
#include <string_view>
#include <utility>
#include <vector>

namespace game::resources {

namespace {
using texture_key = er::asset_key<er::texture>;

// Blocks take one hit per texture, going from the last texture to the first, and
// shatter into more pieces the more hits they take. The size is left out because
// level spawning sizes them to the grid.
prefab make_block(gc::material_kind kind, const std::vector<texture_key> &textures, prefab_key shrapnel,
                  int pieces_per_hit, const std::vector<gc::possible_drop> &pills) {
  const int hit_count = static_cast<int>(textures.size());
  return {.components = {
              ec::position{},
              ec::collider{.layer = collision_layers::blocks},
              ec::sprite{.texture = textures.back()},
              gc::health{.value = hit_count, .damage_textures = textures},
              gc::drops{.guaranteed = {{.prefab = shrapnel, .count = pieces_per_hit * hit_count}}, .one_of = pills},
              gc::material{.kind = kind},
              gc::prevent_win{},
          }};
}

prefab make_collectible(texture_key texture, const collectible_settings &settings,
                        const std::vector<component_variant> &effects) {
  prefab collectible = {.components = {
                            ec::position{},
                            ec::collider{.half_extents = {settings.width * 0.5F, settings.height * 0.5F}},
                            ec::sprite{.texture = texture, .size = {settings.width, settings.height}},
                            rendering_layers::collectibles,
                            ec::velocity{},
                            gc::sent_to_nearest_collector{.speed = settings.fall_speed},
                            gc::collectible{},
                            gc::material{.kind = gc::material_kind::COLLECTIBLE},
                        }};
  collectible.components.insert(collectible.components.end(), effects.begin(), effects.end());
  return collectible;
}

prefab make_shrapnel(texture_key texture, int points, const shrapnel_settings &settings) {
  return {.components = {
              ec::position{},
              ec::collider{.half_extents = {settings.size * 0.5F, settings.size * 0.5F}},
              ec::sprite{.texture = texture, .size = {settings.size, settings.size}},
              rendering_layers::collectibles,
              ec::velocity{},
              gc::thrown_randomly{.min_speed = settings.min_throw_speed, .max_speed = settings.max_throw_speed},
              gc::gravity{.acceleration = {0.0F, settings.gravity}},
              gc::bounces{.layers = collision_layers::walls},
              gc::collectible{},
              gc::score_value{.points = points},
              gc::resizes_collector{.width_change = -settings.paddle_width_loss},
              gc::material{.kind = gc::material_kind::SHRAPNEL},
          }};
}

gc::three_sliced_look load_paddle_look(er::assets<er::texture> &textures, std::string_view name) {
  const auto load_part = [&](std::string_view part) {
    return textures.load_asset(std::format("data/textures/paddle_intact_{}_{}.png", name, part));
  };
  return {.left = load_part("left"), .center = load_part("mid"), .right = load_part("right")};
}

} // namespace

std::expected<prefab, std::string> prefab_registry::instantiate(std::string_view name) const {
  const auto it = name_to_key_.find(name);
  if (it == name_to_key_.end()) {
    return std::unexpected(std::format("Missing prefab '{}'", name));
  }

  return instantiate(it->second);
}

prefab prefab_registry::instantiate(prefab_key key) const {
  prefab copy = prefabs_.at(key.index);
  copy.set(gc::level_entity{});
  return copy;
}

void prefab_registry::initialize_hardcoded_prefab_registry(const configuration &config,
                                                           er::assets<er::texture> &textures) {

  const auto paddle_half_extents = Vector2{config.paddle.width * 0.5F, config.paddle.height * 0.5F};
  const auto ball_size = Vector2{config.ball.size, config.ball.size};
  const auto ball_half_extents = Vector2{ball_size.x * 0.5F, ball_size.y * 0.5F};

  const auto normal_look = load_paddle_look(textures, "normal");

  add_prefab(
      "Paddle",
      {.components = {
           ec::position{},
           ec::collider{.half_extents = paddle_half_extents, .layer = collision_layers::deflectors},
           ec::horizontal_three_sliced_sprite{
               .left = normal_look.left,
               .center = normal_look.center,
               .right = normal_look.right,
               .height = config.paddle.height,
               .width = config.paddle.width,
           },
           gc::sticky_textures{.normal = normal_look, .sticky = load_paddle_look(textures, "sticky")},
           ec::velocity{},
           gc::horizontal_steering{.max_speed = config.paddle.max_speed,
                                   .acceleration = config.paddle.acceleration,
                                   .deceleration = config.paddle.deceleration},
           gc::player_controlled{},
           gc::horizontal_deflector{.max_angle = config.paddle.max_deflection_degrees * DEG2RAD},
           gc::collector{},
           gc::falls_on_death{.hop_speed = config.paddle.fall_hop_speed, .gravity = config.paddle.fall_gravity},
           gc::horizontally_resizable{.min_width = config.paddle.min_width, .max_width = config.paddle.max_width},
           gc::material{.kind = gc::material_kind::PADDLE},
       }});

  add_prefab("Ball", {.components = {
                          ec::position{},
                          ec::collider{.half_extents = ball_half_extents},
                          ec::sprite{
                              .texture = textures.load_asset("data/textures/ball_normal.png"),
                              .size = ball_size,
                          },
                          ec::velocity{},
                          gc::bounces{},
                          gc::deals_damage{},
                          gc::target_speed{.value = config.ball.max_speed, .acceleration = config.ball.acceleration},
                          gc::material{.kind = gc::material_kind::BALL},
                          gc::keep_alive{},
                          gc::splittable{},
                          gc::nudge_from_horizontal{.min_steepness = config.ball.min_steepness_degrees * DEG2RAD},
                          gc::attached_to{},
                          gc::launchable{.speed = config.ball.launch_speed},
                      }});

  // What blocks drop has to be added before them.
  const auto extra_life =
      add_prefab("Extra Life", make_collectible(textures.load_asset("data/textures/collectible_extra_life.png"),
                                                config.collectibles, {gc::adds_lives{.count = 1}}));
  const auto grow_paddle = add_prefab(
      "Grow Paddle", make_collectible(textures.load_asset("data/textures/collectible_grow.png"), config.collectibles,
                                      {gc::resizes_collector{.width_change = config.collectibles.paddle_width_step},
                                       gc::changes_collector_stickiness{.is_sticky = false}}));
  const auto multi_ball = add_prefab(
      "Multi Ball",
      make_collectible(textures.load_asset("data/textures/collectible_multi.png"), config.collectibles,
                       {gc::splits{.copy_count = config.collectibles.multi_ball_new_count,
                                   .min_angle = config.collectibles.multi_ball_min_angle_degrees * DEG2RAD,
                                   .max_angle = config.collectibles.multi_ball_max_angle_degrees * DEG2RAD}}));
  const auto slow_balls = add_prefab(
      "Slow Balls", make_collectible(textures.load_asset("data/textures/collectible_slow.png"), config.collectibles,
                                     {gc::slows_down{.factor = config.collectibles.slow_balls_factor,
                                                     .min_speed = config.collectibles.min_slowed_ball_speed}}));
  const auto sticky_paddle = add_prefab(
      "Sticky Paddle", make_collectible(textures.load_asset("data/textures/collectible_sticky.png"),
                                        config.collectibles, {gc::changes_collector_stickiness{.is_sticky = true}}));

  const auto green_shrapnel =
      add_prefab("Green Shrapnel", make_shrapnel(textures.load_asset("data/textures/shrapnel_green.png"),
                                                 config.shrapnel.green_block_points, config.shrapnel));
  const auto silver_shrapnel =
      add_prefab("Silver Shrapnel", make_shrapnel(textures.load_asset("data/textures/shrapnel_silver.png"),
                                                  config.shrapnel.silver_block_points, config.shrapnel));
  const auto gold_shrapnel =
      add_prefab("Gold Shrapnel", make_shrapnel(textures.load_asset("data/textures/shrapnel_gold.png"),
                                                config.shrapnel.gold_block_points, config.shrapnel));

  const std::vector<gc::possible_drop> pills = {
      {.prefab = extra_life, .percent = config.collectibles.extra_life_chance},
      {.prefab = grow_paddle, .percent = config.collectibles.grow_paddle_chance},
      {.prefab = multi_ball, .percent = config.collectibles.multi_ball_chance},
      {.prefab = slow_balls, .percent = config.collectibles.slow_balls_chance},
      {.prefab = sticky_paddle, .percent = config.collectibles.sticky_paddle_chance},
  };

  add_prefab("Normal Block",
             make_block(gc::material_kind::GREEN_BLOCK, {textures.load_asset("data/textures/block_green.png")},
                        green_shrapnel, config.shrapnel.pieces_per_hit, pills));
  add_prefab("Hard Block", make_block(gc::material_kind::SILVER_BLOCK,
                                      {textures.load_asset("data/textures/block_silver_cracked.png"),
                                       textures.load_asset("data/textures/block_silver.png")},
                                      silver_shrapnel, config.shrapnel.pieces_per_hit, pills));
  add_prefab("Very Hard Block", make_block(gc::material_kind::GOLD_BLOCK,
                                           {textures.load_asset("data/textures/block_gold_super_cracked.png"),
                                            textures.load_asset("data/textures/block_gold_cracked.png"),
                                            textures.load_asset("data/textures/block_gold.png")},
                                           gold_shrapnel, config.shrapnel.pieces_per_hit, pills));

  // Without health it can't be damaged, and it isn't needed to win.
  add_prefab("Indestructible Block", {.components = {
                                          ec::position{},
                                          ec::collider{.layer = collision_layers::blocks},
                                          ec::sprite{.texture = textures.load_asset("data/textures/block_brown.png")},
                                          gc::material{.kind = gc::material_kind::METAL_BLOCK},
                                      }});

  // Will need to compute the size/position dynamically for those.
  add_prefab("Wall Collision", {.components = {
                                    ec::position{},
                                    ec::collider{.layer = collision_layers::walls},
                                    ec::sprite{.texture = textures.load_asset("data/textures/wall.png")},
                                    gc::material{.kind = gc::material_kind::WALL},
                                }});
}

} // namespace game::resources
