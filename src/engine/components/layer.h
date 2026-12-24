#pragma once

namespace engine::components {

struct layer {
  int value = 0; // Higher layers are drawn on top of lower ones.
};

} // namespace engine::components
