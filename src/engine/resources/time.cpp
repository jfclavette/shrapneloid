#include "time.h"

#include <chrono>

namespace engine::resources {
namespace {
double now_seconds() {
  return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
}
} // namespace

time::time() : last_frame_timestamp_(now_seconds()) {}

void time::update() {
  const double timestamp = now_seconds();
  frame_delta_ = timestamp - last_frame_timestamp_;
  last_frame_timestamp_ = timestamp;
}
} // namespace engine::resources
