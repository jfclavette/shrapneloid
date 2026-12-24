#include "movement.h"

#include <algorithm>
#include <cmath>
#include <raymath.h>

#include "engine/physics.h"
#include "game/actions.h"

namespace game {

namespace {
// Short enough that a ball moves less than half its size per step, so it can't
// skip through a block.
constexpr float max_step_seconds = 1.0F / 240.0F;

float move_toward(float current, float target, float max_change) {
  return current + std::clamp(target - current, -max_change, max_change);
}

void apply_steering(world_view world, float delta_seconds) {
  auto view = world.query<gc::horizontal_steering, ec::velocity>();
  for (auto [e, steering, velocity] : view) {
    if (steering.mouse_velocity != 0.0F) {
      velocity.value.x = steering.mouse_velocity;
      continue;
    }

    // Once the mouse stops, it coasts like it would with the keyboard. Quick
    // mouse movements would send it all the way to the wall otherwise.
    velocity.value.x = std::clamp(velocity.value.x, -steering.max_speed, steering.max_speed);

    const float target_speed = steering.direction * steering.max_speed;
    const float rate = steering.direction != 0.0F ? steering.acceleration : steering.deceleration;
    velocity.value.x = move_toward(velocity.value.x, target_speed, rate * delta_seconds);
  }
}

void approach_target_speeds(world_view world, float delta_seconds) {
  auto view = world.query<gc::target_speed, ec::velocity>();
  for (auto [e, target, velocity] : view) {
    const float current_speed = Vector2Length(velocity.value);
    const float speed = move_toward(current_speed, target.value, target.acceleration * delta_seconds);
    velocity.value = Vector2Normalize(velocity.value) * speed;
  }
}

void apply_gravity(world_view world, float delta_seconds) {
  auto view = world.query<gc::gravity, ec::velocity>();
  for (auto [e, gravity, velocity] : view) {
    velocity.value += gravity.acceleration * delta_seconds;
  }
}

struct horizontal_range {
  float min;
  float max;
};

// Where the center of something steered can be, so that it stays between the
// walls along with what's stuck to its sides.
horizontal_range find_allowed_range(world_view world, const gr::configuration &config, engine::entity steered,
                                    const ec::collider &collider) {
  float left_extent = collider.half_extents.x;
  float right_extent = collider.half_extents.x;
  auto view = world.query<gc::attached_to, ec::collider>();
  for (auto [e, attached, attached_collider] : view) {
    if (attached.target == steered) {
      left_extent = std::max(left_extent, attached_collider.half_extents.x - attached.offset.x);
      right_extent = std::max(right_extent, attached_collider.half_extents.x + attached.offset.x);
    }
  }

  const auto wall = static_cast<float>(config.wall_thickness);
  const auto field_width = static_cast<float>(config.playing_field_width);
  const float min_x = wall + left_extent;
  return {.min = min_x, .max = std::max(min_x, field_width - wall - right_extent)};
}

// Everything that's steered shares the same position, so that paddles stay lined
// up. Wider ones reach the walls first, and wait there until the others are back.
void keep_steered_between_walls(world_view world, const gr::configuration &config) {
  const float center_x = static_cast<float>(config.playing_field_width) * 0.5F;
  auto view = world.query<gc::horizontal_steering, ec::position, ec::velocity, ec::collider>();

  // The one that got the furthest leads, the others were held back by a wall.
  float shared_x = center_x;
  for (auto [e, steering, position, velocity, collider] : view) {
    if (std::abs(position.value.x - center_x) > std::abs(shared_x - center_x)) {
      shared_x = position.value.x;
    }
  }

  for (auto [e, steering, position, velocity, collider] : view) {
    const auto range = find_allowed_range(world, config, e, collider);
    position.value.x = std::clamp(shared_x, range.min, range.max);

    // Walls absorb the momentum, so steering away responds right away.
    const float held_back = shared_x - position.value.x;
    if (held_back * velocity.value.x > 0.0F) {
      velocity.value.x = 0.0F;
    }
  }
}

} // namespace

void split_frame_into_steps(world_view /*world*/, resource_container &resources, command_queue & /*commands*/) {
  const auto frame_seconds = static_cast<float>(resources.get<er::time>().frame_delta_seconds());
  const int count = std::max(1, static_cast<int>(std::ceil(frame_seconds / max_step_seconds)));

  resources.get<gr::simulation_step>() = {.count_per_frame = count,
                                          .seconds = frame_seconds / static_cast<float>(count)};
}

void steer_from_input(world_view world, resource_container &resources, command_queue & /*commands*/) {
  float direction = 0.0F;
  if (is_action_down(resources, actions::LEFT)) {
    direction -= 1.0F;
  }
  if (is_action_down(resources, actions::RIGHT)) {
    direction += 1.0F;
  }

  // The velocity that covers the distance over this frame.
  const float mouse_distance =
      resources.get<er::input>().mouse_delta().x * resources.get<gr::configuration>().paddle.mouse_sensitivity;
  const auto delta_seconds = static_cast<float>(resources.get<er::time>().frame_delta_seconds());
  const float mouse_velocity = delta_seconds > 0.0F ? mouse_distance / delta_seconds : 0.0F;

  auto view = world.query<gc::player_controlled, gc::horizontal_steering>();
  for (auto [e, controlled, steering] : view) {
    steering.direction = direction;
    steering.mouse_velocity = mouse_velocity;
  }
}

void nudge_from_horizontal(world_view world, resource_container & /*resources*/, command_queue & /*commands*/) {
  auto view = world.query<gc::nudge_from_horizontal, ec::velocity>();
  for (auto [e, nudge, velocity] : view) {
    const float speed = Vector2Length(velocity.value);
    const float min_vertical_speed = speed * std::sin(nudge.min_steepness);
    if (std::abs(velocity.value.y) >= min_vertical_speed) {
      continue;
    }

    const float horizontal_speed = speed * std::cos(nudge.min_steepness);
    velocity.value = {std::copysign(horizontal_speed, velocity.value.x),
                      std::copysign(min_vertical_speed, velocity.value.y)};
  }
}

void move_entities(world_view world, resource_container &resources, command_queue & /*commands*/) {
  const auto &config = resources.get<gr::configuration>();
  const float delta_seconds = resources.get<gr::simulation_step>().seconds;
  apply_steering(world, delta_seconds);
  approach_target_speeds(world, delta_seconds);
  apply_gravity(world, delta_seconds);
  engine::apply_velocities(world, delta_seconds);
  keep_steered_between_walls(world, config);
}

} // namespace game
