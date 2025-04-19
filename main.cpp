#include "game_engine_types.h"
#include "game_engine.h"
#include "game_logic.h"
#include "game_configs.h"
#include "graphics.h"
#include "game_logic_types.h"
#include "utils.h"
#include <ncurses.h>


int main() {
    game_engine::GameEngine game_engine;
    game_logic::GameLogicController logic_controller;
    graphics::init();
    game_engine::init(game_engine);
    game_logic::init_game_logic(logic_controller, game_engine);
    game_logic::show_press_button_prompt();
    game_logic::wait_until_press_button();
    game_engine::reset_tick(game_engine);
    auto last_sample_ts = game_engine.last_tick_ts;
    auto spawn_tick = 0;
    int screen_rendered = 0;
    float average_fps = 0;
    for (;;) {
        if (logic_controller.is_game_over) {
            int c = getch();
            switch (c)
            {
            case 'r':
            case 'R':
                game_engine::init(game_engine);
                game_logic::init_game_logic(logic_controller, game_engine);
                game_engine::reset_tick(game_engine);
                break;
            default:
                break;
            }
            continue;
        }
        if (!game_engine::is_ticked(game_engine)) {
            continue;
        }
        timeout(0);
        int c = getch();
        switch (c)
        {
           case ' ':
                logic_controller.player->player_want_to_jump = true;
                break;
           default:
                break;
        }
        game_engine::reset_tick(game_engine);
        clear();

        game_engine::update_game_state(game_engine);
        if (logic_controller.player->player_want_to_jump) {
            game_utils::log_file << "Jump! " << std::endl;
            logic_controller.player->game_state_obj->velocity_row_per_tick = -JUMP_VELOCITY;
            logic_controller.player->player_want_to_jump = false;
        }
        game_logic::spawn_pipe_if_needed(game_engine, logic_controller);
        if (game_logic::does_player_meet_game_over_condition(logic_controller, game_engine)) { 
            move(0, 0);
            printw("Game Over!  Press 'r' to restart the game");
            logic_controller.is_game_over = true;
        }
        game_logic::score_handling(logic_controller);
        move(0,0);
        printw("%d", logic_controller.score);

        screen_rendered++;
        if (game_engine::is_sample_time(last_sample_ts, FPS_SAMPLE_INTERVAL_MILISEC)) {
            average_fps = (float) screen_rendered / (float) FPS_SAMPLE_INTERVAL_MILISEC * (float) 1000;
            last_sample_ts = std::chrono::high_resolution_clock::now();
            screen_rendered = 0;
        }
        game_logic::cleanup_game_logic(logic_controller, game_engine);
        game_engine::cleanup_game_state(game_engine);
        move(0, game_engine.max_col - 10);
        printw("%.2f", average_fps);
        refresh();
    }
}
