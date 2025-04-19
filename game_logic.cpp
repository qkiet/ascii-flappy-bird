#include "game_logic.h"
#include "game_configs.h"
#include "utils.h"
#include <ncurses.h>

void game_logic::init_game_state_for_this_game(game_system::GameState &game_state, bool load_resource) {
    if (load_resource) {
        std::unique_ptr<game_system::GameObject> bird_object = std::make_unique<game_system::GameObject>();
        game_utils::read_sprite_from_file("assets/bird.txt", bird_object->sprite);
        game_state.player = std::move(bird_object);

    }
    game_logic::initialize_bird_game_object(*game_state.player);
    game_state.pipe_objects.clear();
}

void game_logic::init(game_logic::GameLogicState &game_logic_state) {
    game_logic_state.player_want_to_jump = false;
    game_logic_state.score = 0;
    game_logic_state.is_game_over = false;
}

void game_logic::show_press_button_prompt() {
    move(0,0);
    printw("Press any button to continue...");
}

void game_logic::wait_until_press_button() {
    getch();
}

void game_logic::initialize_bird_game_object(game_system::GameObject &bird) {
    bird.pos_col = INITIAL_BIRD_COL;
    bird.pos_row = INITIAL_BIRD_ROW;
    bird.velocity_col_per_tick = 0;
    bird.velocity_row_per_tick = 0;
    bird.accelerate_row_per_tick = 0.05;
    bird.accelerate_col_per_tick = 0;
}


void game_logic::initialize_pipe_object(game_system::GameObject &pipe) {
    // Yes, the macro is lying. Thi game is about a static bird and moving pipe...
    pipe.velocity_col_per_tick = -BIRD_VELOCITY;
    pipe.velocity_row_per_tick = 0;
    pipe.accelerate_row_per_tick = 0;
    pipe.accelerate_col_per_tick = 0;
    pipe.is_scored = false;
}


bool game_logic::does_player_meet_game_over_condition(const game_system::GameState &game_state, int max_row) {
    for (const auto &pipe: game_state.pipe_objects) {
        if (!game_system::two_game_object_collide(*game_state.player, *pipe)) {
            continue;
        }
        game_utils::log_file << "Game over because collide with pipe object " << pipe.get() << "!" << std::endl;
        return true;
    }
    // Only game over if bird fall to ground
    if ((*game_state.player).pos_row + (float) (*game_state.player).sprite.vertical_length >= (float) max_row) {
        game_utils::log_file    << "Game over because fall to ground with bird.pos_row=" << (*game_state.player).pos_row 
                    << ", bird.sprite.vertical_length="<< (*game_state.player).sprite.vertical_length
                    << ", max_row="<< max_row
                    << "!" << std::endl;
        return true;
    }
    return false;
}

void game_logic::score_handling(const game_system::GameState &game_state, game_logic::GameLogicState &game_logic) {
    game_utils::log_file << "score_handling..." << std::endl;
    for (const auto &pipe: game_state.pipe_objects) {
        if ((*pipe).is_scored) {
            continue;
        }
        float col_diff = std::abs((*game_state.player).pos_col - (*pipe).pos_col);
        game_utils::log_file << "col_diff=" << col_diff << std::endl;
        if (col_diff > COLUMN_DIFF_TO_SCORE) {
            continue;
        }
        (*pipe).is_scored = true;
        game_logic.score++;
    }
}

void game_logic::spawn_pipe(game_system::GameState &game_state, int max_row, int max_col) {
    static bool is_srand_set = false;
    if (!is_srand_set) {
        std::srand(std::time({}));
        is_srand_set = true;
    }
    static bool is_asset_loaded = false;
    // Store 2 prototype pipe game object to be copied to game state
    // prototype_pipe_object[0] is normal pipe
    // prototype_pipe_object[1] is inverted pipe
    static game_system::GameObject prototype_pipe_object[2];
    if (!is_asset_loaded) {
        game_utils::read_sprite_from_file("assets/pipe.txt", prototype_pipe_object[0].sprite);
        game_utils::read_sprite_from_file("assets/pipe_inverted.txt", prototype_pipe_object[1].sprite);
        // Place normal pipe in the ground
        prototype_pipe_object[0].pos_col = max_col - prototype_pipe_object[0].sprite.horizontal_length;
        prototype_pipe_object[0].pos_row = max_row - prototype_pipe_object[0].sprite.vertical_length;
        game_logic::initialize_pipe_object(prototype_pipe_object[0]);
        // Place normal pipe in the sky
        prototype_pipe_object[1].pos_col = max_col - prototype_pipe_object[1].sprite.horizontal_length;
        prototype_pipe_object[1].pos_row = 0;
        game_logic::initialize_pipe_object(prototype_pipe_object[1]);
        is_asset_loaded = true;
    }
    const int choice = std::rand() % 2;
    std::unique_ptr<game_system::GameObject> copied_pipe = std::make_unique<game_system::GameObject>(prototype_pipe_object[choice]);
    game_state.pipe_objects.push_back(std::move(copied_pipe));
}