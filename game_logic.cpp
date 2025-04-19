#include "game_logic.h"
#include "game_configs.h"
#include "utils.h"
#include <ncurses.h>

static bool is_loaded = false;

static graphics::Sprite prototype_pipe_sprite[2];
// Store 2 prototype pipe game object to be copied to game state
// prototype_pipe_game_object[0] is normal pipe
// prototype_pipe_game_object[1] is inverted pipe
static graphics::Sprite prototype_bird_sprite;


static void load_resource();
static void add_player_to_game_logic_state(game_logic::GameLogicController &game_logic_state, game_logic::PlayerObject &player);
static void input_handling(game_logic::GameLogicController &game_logic_state, game_engine::GameEngine &game_state, int c);

static void load_resource() {
    if (is_loaded) {
        return;
    }
    game_utils::read_sprite_from_file("assets/pipe.txt", prototype_pipe_sprite[0]);
    game_utils::read_sprite_from_file("assets/pipe_inverted.txt", prototype_pipe_sprite[1]);
    game_utils::read_sprite_from_file("assets/bird.txt", prototype_bird_sprite);
    is_loaded = true;
}

static void add_player_to_game_logic_state(game_logic::GameLogicController &game_logic_state, game_logic::PlayerObject &player) {
    game_logic_state.player.reset(new game_logic::PlayerObject(player));
}

// static void input_handling(game_logic::GameLogicController &game_logic_state, game_engine::GameEngine &game_state, int c) {
//     switch (c)
//     {
//     case 'r':
//     case 'R':
//         /* code */
//         break;
    
//     default:
//         break;
//     }
// }

void game_logic::init_game_logic(game_logic::GameLogicController &game_logic_state, game_engine::GameEngine &game_state) {
    load_resource();
    // Init game logic state
    game_logic_state.player.reset();
    game_logic_state.pipe_objects.clear();
    game_logic_state.score = 0;
    game_logic_state.is_game_over = false;
    game_logic_state.pipe_spawn_tick = 0;

    // Init player and add to game state and game logic state
    std::shared_ptr<game_engine::GameObject> player_game_obj = std::make_shared<game_engine::GameObject>();
    player_game_obj->sprite = prototype_bird_sprite;
    game_logic::PlayerObject player = {
        .game_state_obj = player_game_obj,
    };
    game_logic::init_player(player);
    game_engine::add_new_object(game_state, player_game_obj);
    add_player_to_game_logic_state(game_logic_state, player);
}


// void game_logic::update_game_logic(game_logic::GameLogicController &game_logic_state, game_engine::GameEngine &game_state) {
//     timeout(0);
//     int c = getch();
//     input_handling(game_logic_state, game_state, c);
// }

void game_logic::show_press_button_prompt() {
    move(0,0);
    printw("Press any button to continue...");
}

void game_logic::wait_until_press_button() {
    getch();
}

void game_logic::init_player(game_logic::PlayerObject &player) {
    player.player_want_to_jump = false;
    player.game_state_obj->pos_col = INITIAL_BIRD_COL;
    player.game_state_obj->pos_row = INITIAL_BIRD_ROW;
    player.game_state_obj->velocity_col_per_tick = 0;
    player.game_state_obj->velocity_row_per_tick = 0;
    player.game_state_obj->accelerate_row_per_tick = 0.05;
    player.game_state_obj->accelerate_col_per_tick = 0;
}


void game_logic::init_pipe(game_logic::PipeObject &pipe) {
    // Yes, the macro is lying. Thi game is about a static bird and moving pipe...
    pipe.game_state_obj->velocity_col_per_tick = -BIRD_VELOCITY;
    pipe.game_state_obj->velocity_row_per_tick = 0;
    pipe.game_state_obj->accelerate_row_per_tick = 0;
    pipe.game_state_obj->accelerate_col_per_tick = 0;
    pipe.is_scored = false;
}


bool game_logic::does_player_meet_game_over_condition(const game_logic::GameLogicController &game_logic_state, const game_engine::GameEngine &game_state) {
    for (const auto &pipe: game_logic_state.pipe_objects) {
        if (!game_engine::two_game_object_collide(*game_logic_state.player->game_state_obj, *pipe->game_state_obj)) {
            continue;
        }
        game_utils::log_file << "Game over because collide with pipe object " << pipe.get() << "!" << std::endl;
        return true;
    }
    // Only game over if bird fall to ground
    game_engine::GameObject player_obj = *game_logic_state.player->game_state_obj;
    if (player_obj.pos_row + (float) player_obj.sprite.vertical_length >= (float) game_state.max_row) {
        game_utils::log_file    << "Game over because fall to ground with player_obj.pos_row=" << player_obj.pos_row 
                    << ", player_obj.sprite.vertical_length="<< player_obj.sprite.vertical_length
                    << ", max_row="<< (float) game_state.max_row
                    << "!" << std::endl;
        return true;
    }
    return false;
}

void game_logic::score_handling(game_logic::GameLogicController &game_logic_state) {
    for (const auto &pipe: game_logic_state.pipe_objects) {
        if (pipe->is_scored) {
            continue;
        }
        float col_diff = std::abs(game_logic_state.player->game_state_obj->pos_col - pipe->game_state_obj->pos_col);
        if (col_diff > COLUMN_DIFF_TO_SCORE) {
            continue;
        }
        pipe->is_scored = true;
        game_logic_state.score++;
    }
}

void game_logic::spawn_pipe_if_needed(game_engine::GameEngine &game_state, GameLogicController &game_logic_state) {
    if (game_logic_state.pipe_spawn_tick++ >= SPAWN_PIPE_INTERVAL_TICKS) {
        game_logic::spawn_pipe(game_state, game_logic_state);
        game_logic_state.pipe_spawn_tick = 0;
    }
}

void game_logic::spawn_pipe(game_engine::GameEngine &game_state, game_logic::GameLogicController &game_logic_state) {
    load_resource();
    static bool is_srand_set = false;
    if (!is_srand_set) {
        std::srand(std::time({}));
        is_srand_set = true;
    }
    const int choice = std::rand() % 2;
    std::shared_ptr<game_engine::GameObject> pipe_game_obj = std::make_shared<game_engine::GameObject>();
    pipe_game_obj->sprite = prototype_pipe_sprite[choice];
    game_logic::PipeObject pipe = {
        .game_state_obj = pipe_game_obj,
    };

    if (0 == choice) {
        pipe.game_state_obj->pos_col = game_state.max_col - prototype_pipe_sprite[choice].horizontal_length;
        pipe.game_state_obj->pos_row = game_state.max_row - prototype_pipe_sprite[choice].vertical_length;
    } else {
        pipe.game_state_obj->pos_col = game_state.max_col - prototype_pipe_sprite[choice].horizontal_length;
        pipe.game_state_obj->pos_row = 0;
    }
    game_logic::init_pipe(pipe);
    game_engine::add_new_object(game_state, pipe_game_obj);
    game_logic_state.pipe_objects.push_back(std::make_unique<game_logic::PipeObject>(pipe));
}

// @todo: we should really not use this function, let clean up game objects on the fly instead of putting
// it like this
void game_logic::cleanup_game_logic(game_logic::GameLogicController &game_logic_state, const game_engine::GameEngine &game_state) {
    // Split pipe and player handling into 2 section because player need special handling
    std::vector<std::vector<std::unique_ptr<game_logic::PipeObject> >::const_iterator > delete_its;
    for (auto it = game_logic_state.pipe_objects.begin(); it != game_logic_state.pipe_objects.end(); it++) {
        if (game_engine::is_game_object_out_of_screen(*(*it)->game_state_obj, game_state.max_row, game_state.max_col)) {
            game_utils::log_file << "out of bound! " << std::endl;
            delete_its.push_back(it);
        }
    }
    for (auto it: delete_its) {
        game_logic_state.pipe_objects.erase(it);
    }
}
