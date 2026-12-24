#include "engine/engine.h"
#include "game/engine_definition.h"
#include "game/resources/configuration.h"
#include "game/states/game_state_machine.h"

int main() {
  // TODO: Read the config from files. Default values for now.
  const game::resources::configuration config;

  engine::engine<game::engine_definition> engine(game::resources::extract_engine_configuration(config), config);
  game::game_state_machine game;
  engine.run(game);
}
