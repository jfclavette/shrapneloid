#pragma once

#include <raylib.h>
#include <vector>

#include "engine/resources/configuration.h"
#include "game/aliases.h"

namespace game::resources {

// Unless noted otherwise, sizes are in pixels, speeds in pixels per second, and
// accelerations in pixels per second, per second. Angles are in degrees here,
// and in radians everywhere else.

// Tweaking physics settings such as ball speed/acceleration/size, paddle size and block size,
// might result in incorrect or unpredictable behavior. Increasing block size in particular would
// make the current campaign invalid. You would need to reduce the level sizes to get it to load.

struct ball_settings {
  float size = 24.0F;
  float launch_speed = 675.0F;
  float max_speed = 1800.0F;
  float acceleration = 12.5F;

  // From horizontal. Flatter balls would bounce between the walls for too long.
  float min_steepness_degrees = 15.0F;
};

struct paddle_settings {
  float width = 176.0F;
  float min_width = 88.0F; // The ends alone take up 88.
  float max_width = 264.0F;
  float height = 44.0F;
  float max_speed = 900.0F;
  float acceleration = 6000.0F;
  float deceleration = 4500.0F;
  float mouse_sensitivity = 1.0F;       // Pixels moved for each pixel of the mouse.
  float max_deflection_degrees = 60.0F; // At the very edge of the paddle.

  // When a life is lost, it hops into the playing field, then falls out of it.
  float fall_hop_speed = 450.0F;
  float fall_gravity = 900.0F;
};

struct collectible_settings {
  float width = 80.0F;
  float height = 28.0F;

  // Chances that a broken block drops each one, in percent. Whatever is left of
  // the 100% drops nothing.
  int extra_life_chance = 1;
  int grow_paddle_chance = 3;
  int multi_ball_chance = 3;
  int slow_balls_chance = 3;
  int sticky_paddle_chance = 3;

  float fall_speed = 225.0F;

  float paddle_width_step = 44.0F;

  int multi_ball_new_count = 2; // For each ball in play.
  // How far the new balls turn away from the original, to either side.
  float multi_ball_min_angle_degrees = 15.0F;
  float multi_ball_max_angle_degrees = 45.0F;

  float slow_balls_factor = 0.5F;
  float min_slowed_ball_speed = 250.0F;
};

struct shrapnel_settings {
  float size = 16.0F;

  int pieces_per_hit = 2; // For each hit that the block takes to break.

  // For each piece that's caught, by the block it comes from.
  int green_block_points = 10;
  int silver_block_points = 15;
  int gold_block_points = 25;

  float paddle_width_loss = 1.0F; // For each piece that's caught.
  float gravity = 500.0F;

  // Slow enough that pieces from the top row don't leave the screen before they
  // start falling.
  int min_throw_speed = 60;
  int max_throw_speed = 180;
};

class configuration {
public:
  configuration();

  int render_width = 1920;
  int render_height = 1080;

  int block_width = 88;
  int block_height = 44;

  int playing_field_width = 1440;
  int playing_field_height = 1080;
  int wall_thickness = 16;

  float music_volume = 0.5F; // From 0 to 1.

  int starting_lives = 3;
  ball_settings ball;
  paddle_settings paddle;
  collectible_settings collectibles;
  shrapnel_settings shrapnel;

  std::vector<KeyboardKey> key_mappings;
};

er::configuration extract_engine_configuration(const configuration &game_config);

} // namespace game::resources
