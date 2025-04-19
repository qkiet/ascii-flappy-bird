#include "game_system_types.h"
#include "game_system.h"
#include "game_logic.h"
#include "game_configs.h"
#include "graphics.h"
#include "game_logic_types.h"
#include "utils.h"
#include <ncurses.h>


int main() {
    game_system::GameState global_state;
    game_logic::GameLogicState global_logic_state;
    graphics::init();
    game_system::init_game_state(global_state);
    game_logic::init_game_logic(global_logic_state, global_state);
    game_logic::show_press_button_prompt();
    game_logic::wait_until_press_button();
    auto last_tick_ts = std::chrono::high_resolution_clock::now();
    auto last_sample_ts = last_tick_ts;
    auto spawn_tick = 0;
    int screen_rendered = 0;
    float average_fps = 0;
    for (;;) {
        if (global_logic_state.is_game_over) {
            int c = getch();
            switch (c)
            {
            case 'r':
            case 'R':
                game_system::init_game_state(global_state);
                game_logic::init_game_logic(global_logic_state, global_state);
                last_tick_ts = std::chrono::high_resolution_clock::now();
                break;
            default:
                break;
            }
            continue;
        }
        if (!game_system::is_ticked(last_tick_ts)) {
            continue;
        }
        timeout(0);
        int c = getch();
        switch (c)
        {
           case ' ':
                global_logic_state.player->player_want_to_jump = true;
                break;
           default:
                break;
        }
        last_tick_ts = std::chrono::high_resolution_clock::now();
        if (spawn_tick++ >= SPAWN_PIPE_INTERVAL_TICKS) {
            game_logic::spawn_pipe(global_state, global_logic_state);
            spawn_tick = 0;
        }
        clear();

        game_system::update_game_state(global_state);
        if (global_logic_state.player->player_want_to_jump) {
            game_utils::log_file << "Jump! " << std::endl;
            global_logic_state.player->game_state_obj->velocity_row_per_tick = -JUMP_VELOCITY;
            global_logic_state.player->player_want_to_jump = false;
        }

        if (game_logic::does_player_meet_game_over_condition(global_logic_state, global_state)) { 
            move(0, 0);
            printw("Game Over!  Press 'r' to restart the game");
            global_logic_state.is_game_over = true;
        }
        game_logic::score_handling(global_logic_state);
        move(0,0);
        printw("%d", global_logic_state.score);

        screen_rendered++;
        if (game_system::is_sample_time(last_sample_ts, FPS_SAMPLE_INTERVAL_MILISEC)) {
            average_fps = (float) screen_rendered / (float) FPS_SAMPLE_INTERVAL_MILISEC * (float) 1000;
            last_sample_ts = std::chrono::high_resolution_clock::now();
            screen_rendered = 0;
        }
        game_logic::cleanup_game_logic(global_logic_state, global_state);
        game_system::cleanup_game_state(global_state);
        move(0, global_state.max_col - 10);
        printw("%.2f", average_fps);
        refresh();
    }
}
