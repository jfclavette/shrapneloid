#pragma once

namespace game::components {

// Belongs to the current game state, and is destroyed when the state exits.
// Levels use level_entity instead, because they outlive a visit to the pause
// menu.
struct state_entity {};

} // namespace game::components
