#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H
#include "game_engine.h"
#include "game_logic_types.h"

namespace game_logic {
    void init(GameLogicController &logic_controller, game_engine::GameEngine &game_state);
    void step(GameLogicController &logic_controller, game_engine::GameEngine &game_state);
    void show_press_button_prompt();
    void wait_until_press_button();
    void init_player(PlayerObject &player);
    void cleanup_game_logic(GameLogicController &logic_controller, const game_engine::GameEngine &engine);
    void spawn_pipe_if_needed(game_engine::GameEngine &engine, GameLogicController &logic_controller);
    void init_pipe(PipeObject &pipe);
    void spawn_pipe(game_engine::GameEngine &engine, GameLogicController &logic_controller);
    bool does_player_meet_game_over_condition(const GameLogicController &logic_controller, const game_engine::GameEngine &engine);
    void score_handling(GameLogicController &logic_controller);
}

#endif
