#pragma once

namespace engine::resources {
class time {
public:
  time();
  void update(); // Call once per frame.

  double frame_delta_seconds() const { return frame_delta_; }

private:
  double last_frame_timestamp_;
  double frame_delta_ = 0.0;
};
} // namespace engine::resources
