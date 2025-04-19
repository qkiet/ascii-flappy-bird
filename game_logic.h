#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H
#include "game_system.h"
#include "game_logic_types.h"

namespace game_logic {
    extern void init_game_state_for_this_game(game_system::GameState &game_state, bool load_resource);
    extern void init(GameLogicState &game_logic_state);
    extern void show_press_button_prompt();
    extern void wait_until_press_button();
    extern void initialize_bird_game_object(game_system::GameObject &bird);
    extern void initialize_pipe_object(game_system::GameObject &pipe);
    extern void spawn_pipe(game_system::GameState &game_state, int max_row, int max_col);
    extern bool does_player_meet_game_over_condition(const game_system::GameState &game_state, int max_row);
    extern void score_handling(const game_system::GameState &game_state, game_logic::GameLogicState &game_logic);
}

#endif
