#pragma once

namespace game::components {

// Its width can change, within these limits. See apply_resizing().
struct horizontally_resizable {
  float min_width = 0.0F;
  float max_width = 0.0F;
};

} // namespace game::components
