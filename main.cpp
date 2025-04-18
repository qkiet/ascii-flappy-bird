#include "game_system_types.h"
#include "game_system.h"
#include "game_logic.h"
#include "game_configs.h"
#include "graphics.h"
#include "game_logic_types.h"
#include "utils.h"
#include <ncurses.h>


int main() {
    GameState global_state;
    GameLogicState global_logic_state;
    init_graphics();
    init_game_state_for_this_game(global_state, true);
    init_game_logic_state(global_logic_state);
    init_game_screen();
    int max_row, max_col;
    getmaxyx(stdscr, max_row, max_col);
    log_file << "max_row=" << max_row << "; max_col=" << max_col << std::endl;
    wait_until_press_button();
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
                init_game_state_for_this_game(global_state, false);
                init_game_logic_state(global_logic_state);
                last_tick_ts = std::chrono::high_resolution_clock::now();
                break;
            default:
                break;
            }
            continue;
        }
        if (!is_ticked(last_tick_ts)) {
            continue;
        }
        bool player_want_to_jump = false;
        timeout(0);
        int c = getch();
        switch (c)
        {
           case ' ':
              player_want_to_jump = true;
              break;
           default:
              break;
        }
        last_tick_ts = std::chrono::high_resolution_clock::now();
        if (spawn_tick++ >= SPAWN_PIPE_INTERVAL_TICKS) {
            spawn_pipe(global_state, max_row, max_col);
            spawn_tick = 0;
        }
        clear();

        // Split pipe and player handling into 2 section because player need special handling
        std::vector<std::vector<std::unique_ptr<GameObject> >::const_iterator > delete_its;
        for (auto it = global_state.pipe_objects.begin(); it != global_state.pipe_objects.end(); it++) {
            GameObject &pipe = **it;
            if (is_game_object_out_of_bound(pipe, max_row, max_col)) {
                log_file << "out of bound! " << std::endl;
                delete_its.push_back(it);
                continue;
            }
            update_position(pipe);
            render_sprite(pipe.sprite, (int) pipe.pos_row, (int) pipe.pos_col, max_row, max_col);
        }
        if (player_want_to_jump) {
            log_file << "Jump! " << std::endl;
            (*global_state.player).velocity_row_per_tick = -JUMP_VELOCITY;
        }
        update_position(*global_state.player);
        render_sprite((*global_state.player).sprite, (*global_state.player).pos_row, (*global_state.player).pos_col,
                        max_row, max_col);

        if (does_player_meet_game_over_condition(*global_state.player, global_state.pipe_objects, max_row)) { 
            move(0, 0);
            printw("Game Over!  Press 'r' to restart the game");
            global_logic_state.is_game_over = true;
        }
        score_handling(global_state);
        move(0,0);
        printw("%d", global_state.score);
        for (auto it: delete_its) {
            global_state.pipe_objects.erase(it);
        }
        screen_rendered++;
        if (is_sample_time(last_sample_ts, FPS_SAMPLE_INTERVAL_MILISEC)) {
            average_fps = (float) screen_rendered / (float) FPS_SAMPLE_INTERVAL_MILISEC * (float) 1000;
            last_sample_ts = std::chrono::high_resolution_clock::now();
            screen_rendered = 0;
        }
        move(0, max_col - 10);
        printw("%.2f", average_fps);
        refresh();
    }
}
