#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H
#include "game_system.h"
#include "game_logic_types.h"

namespace game_logic {
    void init_game_state_for_this_game(game_system::GameState &game_state, bool load_resource);
    void init(GameLogicState &game_logic_state);
    void show_press_button_prompt();
    void wait_until_press_button();
    void initialize_bird_game_object(game_system::GameObject &bird);
    void initialize_pipe_object(game_system::GameObject &pipe);
    void spawn_pipe(game_system::GameState &game_state, int max_row, int max_col);
    bool does_player_meet_game_over_condition(const game_system::GameState &game_state, int max_row);
    void score_handling(const game_system::GameState &game_state, game_logic::GameLogicState &game_logic);
}

#endif
