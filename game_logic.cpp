#include "game_logic.h"
#include "game_configs.h"
#include "graphics_types.h"
#include "utils.h"
#include <ncurses.h>

static bool is_loaded = false;

static graphics::Sprite prototype_pipe_sprite[2];
// Store 2 prototype pipe game object to be copied to game state
// prototype_pipe_game_object[0] is normal pipe
// prototype_pipe_game_object[1] is inverted pipe
static graphics::Sprite prototype_bird_sprite;


static void load_resource();
static void add_player_to_world(game_logic::GameLogicController &logic_controller, game_logic::PlayerObject &player);
static void input_handling(game_logic::GameLogicController &game_logic_state, game_engine::GameEngine &engine, int c);
static void reset_game_to_playing(game_logic::GameLogicController &logic_controller, game_engine::GameEngine &engine);
static void init_player(game_logic::PlayerObject &player);
static void init_pipe(game_logic::PipeObject &pipe);
static bool does_player_meet_game_over_condition(const game_logic::GameLogicController &logic_controller, const game_engine::GameEngine &engine);
static void spawn_pipe_if_needed(game_engine::GameEngine &engine, game_logic::GameLogicController &logic_controller);
static void score_handling(game_logic::GameLogicController &logic_controller);
static void spawn_pipe(game_engine::GameEngine &engine, game_logic::GameLogicController &logic_controller);
static void cleanup_out_of_screen_pipes(game_logic::GameLogicController &logic_controller, game_engine::GameEngine &engine);

static void load_resource() {
    if (is_loaded) {
        return;
    }
    game_utils::read_sprite_from_file("assets/pipe.txt", prototype_pipe_sprite[0]);
    game_utils::read_sprite_from_file("assets/pipe_inverted.txt", prototype_pipe_sprite[1]);
    game_utils::read_sprite_from_file("assets/bird.txt", prototype_bird_sprite);
    is_loaded = true;
}

static void add_player_to_world(game_logic::GameLogicController &logic_controller, game_logic::PlayerObject &player) {
    logic_controller.player.reset(new game_logic::PlayerObject(player));
}

static void reset_game_to_playing(game_logic::GameLogicController &logic_controller, game_engine::GameEngine &engine) {
    engine.objects.clear();
    logic_controller.pipe_objects.clear();
    logic_controller.score = 0;
    logic_controller.state = game_logic::GameState::PLAYING;
    logic_controller.pipe_spawn_tick = 0;
    std::shared_ptr<game_engine::GameObject> player_game_obj = std::make_shared<game_engine::GameObject>();
    // Init player and add to game state and game logic state
    player_game_obj->sprite = prototype_bird_sprite;
    game_logic::PlayerObject player = {
        .game_obj = player_game_obj,
    };
    init_player(player);
    add_player_to_world(logic_controller, player);
    game_engine::add_new_object(engine, player_game_obj);
    game_engine::set_motion_enable_or_not(engine, true);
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

void game_logic::init(game_logic::GameLogicController &logic_controller, game_engine::GameEngine &engine) {
    load_resource();
    logic_controller.state = GameState::WAIT_TO_START;
}


void game_logic::step(game_logic::GameLogicController &logic_controller, game_engine::GameEngine &engine, int input_character) {
    switch (logic_controller.state)
    {
    case GameState::WAIT_TO_START:
        mvprintw(0, 0, "Press any button to continue...");
        switch (input_character)
        {
        case ERR:
            break;
        default:
            reset_game_to_playing(logic_controller, engine);
            break;
        }
        break;
    case GameState::PLAYING:
        mvprintw(3, 5, "sdsds");
        switch (input_character)
        {
           case ' ':
                logic_controller.player->player_want_to_jump = true;
                break;
           default:
                break;
        }

        if (logic_controller.player->player_want_to_jump) {
            game_utils::log_file << "Jump! " << std::endl;
            logic_controller.player->game_obj->velocity_row_per_tick = -JUMP_VELOCITY;
            logic_controller.player->player_want_to_jump = false;
        }
        spawn_pipe_if_needed(engine, logic_controller);
        if (does_player_meet_game_over_condition(logic_controller, engine)) { 
            move(0, 0);
            printw("Game Over!  Press 'r' to restart the game");
            logic_controller.state = GameState::GAME_OVER;
            game_engine::set_motion_enable_or_not(engine, false);
        }
        score_handling(logic_controller);

        // screen_rendered++;
        // if (game_engine::is_sample_time(last_sample_ts, FPS_SAMPLE_INTERVAL_MILISEC)) {
        //     average_fps = (float) screen_rendered / (float) FPS_SAMPLE_INTERVAL_MILISEC * (float) 1000;
        //     last_sample_ts = std::chrono::high_resolution_clock::now();
        //     screen_rendered = 0;
        // }
        cleanup_out_of_screen_pipes(logic_controller, engine);
        // game_engine::cleanup_game_state(game_engine);
        // move(0, game_engine.max_col - 10);
        // printw("%.2f", average_fps);
        break;
    case GameState::GAME_OVER:
        switch (input_character)
        {
        case 'r':
        case 'R':
            reset_game_to_playing(logic_controller, engine);
            break;
        default:
            break;
        }
        break;
    }
}


static void init_player(game_logic::PlayerObject &player) {
    player.player_want_to_jump = false;
    player.game_obj->pos_col = INITIAL_BIRD_COL;
    player.game_obj->pos_row = INITIAL_BIRD_ROW;
    player.game_obj->velocity_col_per_tick = 0;
    player.game_obj->velocity_row_per_tick = 0;
    player.game_obj->accelerate_row_per_tick = 0.05;
    player.game_obj->accelerate_col_per_tick = 0;
}


static void init_pipe(game_logic::PipeObject &pipe) {
    // Yes, the macro is lying. Thi game is about a static bird and moving pipe...
    pipe.game_obj->velocity_col_per_tick = -BIRD_VELOCITY;
    pipe.game_obj->velocity_row_per_tick = 0;
    pipe.game_obj->accelerate_row_per_tick = 0;
    pipe.game_obj->accelerate_col_per_tick = 0;
    pipe.is_scored = false;
}


static bool does_player_meet_game_over_condition(const game_logic::GameLogicController &logic_controller, const game_engine::GameEngine &engine) {
    for (const auto &pipe: logic_controller.pipe_objects) {
        if (!game_engine::two_game_object_collide(*logic_controller.player->game_obj, *pipe->game_obj)) {
            continue;
        }
        game_utils::log_file << "Game over because collide with pipe object " << pipe.get() << "!" << std::endl;
        return true;
    }
    // Only game over if bird fall to ground
    game_engine::GameObject player_obj = *logic_controller.player->game_obj;
    if (player_obj.pos_row + (float) player_obj.sprite.vertical_length >= (float) engine.max_row) {
        game_utils::log_file    << "Game over because fall to ground with player_obj.pos_row=" << player_obj.pos_row 
                    << ", player_obj.sprite.vertical_length="<< player_obj.sprite.vertical_length
                    << ", max_row="<< (float) engine.max_row
                    << "!" << std::endl;
        return true;
    }
    return false;
}

static void score_handling(game_logic::GameLogicController &logic_controller) {
    for (const auto &pipe: logic_controller.pipe_objects) {
        if (pipe->is_scored) {
            continue;
        }
        float col_diff = std::abs(logic_controller.player->game_obj->pos_col - pipe->game_obj->pos_col);
        if (col_diff > COLUMN_DIFF_TO_SCORE) {
            continue;
        }
        pipe->is_scored = true;
        logic_controller.score++;
    }
}

static void spawn_pipe_if_needed(game_engine::GameEngine &engine, game_logic::GameLogicController &logic_controller) {
    if (logic_controller.pipe_spawn_tick++ < SPAWN_PIPE_INTERVAL_TICKS) {
        return;

    }
    spawn_pipe(engine, logic_controller);
    logic_controller.pipe_spawn_tick = 0;
}

static void spawn_pipe(game_engine::GameEngine &engine, game_logic::GameLogicController &logic_controller) {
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
        .game_obj = pipe_game_obj,
    };

    if (0 == choice) {
        pipe.game_obj->pos_col = engine.max_col - prototype_pipe_sprite[choice].horizontal_length;
        pipe.game_obj->pos_row = engine.max_row - prototype_pipe_sprite[choice].vertical_length;
    } else {
        pipe.game_obj->pos_col = engine.max_col - prototype_pipe_sprite[choice].horizontal_length;
        pipe.game_obj->pos_row = 0;
    }
    init_pipe(pipe);
    auto it = game_engine::add_new_object(engine, pipe_game_obj);
    auto managed_pipe = std::make_unique<game_logic::PipeObject>(pipe);
    logic_controller.pipe_objects.push_back(std::move(managed_pipe));
}

static void cleanup_out_of_screen_pipes(game_logic::GameLogicController &logic_controller, game_engine::GameEngine &engine) {
    // Due to how this game works, we only need to clean up game engine's front game objects
    int num_pipes_to_clean = 0;
    for (auto it = logic_controller.pipe_objects.begin(); it != logic_controller.pipe_objects.end(); it++) {
        auto &pipe = (*it);
        if (!game_engine::is_game_object_out_of_screen(*pipe->game_obj, engine.max_row, engine.max_col)) {
            break;
        }
        num_pipes_to_clean++;
    }
    if (!num_pipes_to_clean) {
        return;
    }
    game_utils::log_file << "num_pipes_to_clean=" << num_pipes_to_clean << std::endl;

    // First game object in game engine is the player, so we skip first element
    auto last_pos_in_engine_obj_to_clean = engine.objects.begin() + num_pipes_to_clean + 1;
    engine.objects.erase(engine.objects.begin() + 1, last_pos_in_engine_obj_to_clean);

    auto last_pos_in_logic_ctrl_to_clean = logic_controller.pipe_objects.begin() + num_pipes_to_clean;
    logic_controller.pipe_objects.erase(logic_controller.pipe_objects.begin(), last_pos_in_logic_ctrl_to_clean);
}
