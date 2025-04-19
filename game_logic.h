#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H
#include "game_engine.h"
#include "game_logic_types.h"

namespace game_logic {
    void init_game_logic(GameLogicController &game_logic_state, game_engine::GameEngine &game_state);
    void update_game_logic(GameLogicController &game_logic_state, game_engine::GameEngine &game_state);
    void init(PlayerObject &game_logic_state);
    void show_press_button_prompt();
    void wait_until_press_button();
    void init_player(PlayerObject &player);
    void cleanup_game_logic(GameLogicController &game_logic_state, const game_engine::GameEngine &game_state);
    void spawn_pipe_if_needed(game_engine::GameEngine &game_state, GameLogicController &game_logic_state);
    void init_pipe(PipeObject &pipe);
    void spawn_pipe(game_engine::GameEngine &game_state, GameLogicController &game_logic_state);
    bool does_player_meet_game_over_condition(const GameLogicController &game_logic_state, const game_engine::GameEngine &game_state);
    void score_handling(GameLogicController &game_logic_state);
}

#endif
