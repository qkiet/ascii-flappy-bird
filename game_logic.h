#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H
#include "game_engine.h"
#include "game_logic_types.h"

namespace game_logic {
    void init(GameLogicController &logic_controller, game_engine::GameEngine &game_state);
    void step(GameLogicController &logic_controller, game_engine::GameEngine &game_state, int input_character);
}

#endif
