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
    game_logic::init(logic_controller, game_engine);
    game_engine::reset_tick(game_engine);
    int screen_rendered = 0;
    for (;;) {
        if (!game_engine::is_ticked(game_engine)) {
            continue;
        }
        int input_character = game_engine::capture_input_character();
        graphics::clear_screen();
        game_logic::step(logic_controller, game_engine, input_character);
        game_engine::step(game_engine);
        graphics::flush_buffer_to_screen();
        game_engine::reset_tick(game_engine);
    }
}
