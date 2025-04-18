
#include <iostream>
#include <chrono>
#include <thread>
#include <string>
#include <ncurses.h>
#include <fstream>
#include <vector>
#include <memory>


#define INITIAL_BIRD_ROW 10
#define INITIAL_BIRD_COL 20
#define BIRD_VELOCITY 1.2
#define FRAME_RATE_HZ 60
#define FPS_SAMPLE_INTERVAL_MILISEC 1000
#define SPAWN_PIPE_INTERVAL_TICKS 50
#define COLUMN_DIFF_TO_SCORE 2.5f
#define JUMP_VELOCITY 0.7f
#define MAX_Y 40
#define MAX_X 70


std::ofstream log_file("debug.log");

struct Sprite {
    int horizontal_length;
    int vertical_length;
    std::string sprite_buffer;
};

// This rotation imply clockwise direction
enum ImageRotation {
    ROTATION_NONE,
    ROTATION_90_DEGREE,
    ROTATION_180_DEGREE,
    ROTATION_270_DEGREE,
};


struct GameObject {
    Sprite sprite;
    float pos_row;
    float pos_col;
    float velocity_row_per_tick;
    float velocity_col_per_tick;
    float accelerate_row_per_tick;
    float accelerate_col_per_tick;
    bool is_scored; // only pipe object need this
};


struct GameState {
    std::unique_ptr<GameObject> player;
    std::vector<std::unique_ptr<GameObject> > pipe_objects;
    int score;
};



bool is_game_object_out_of_bound(const GameObject object, int max_row, int max_col) {
    bool out_of_bound_col = (object.pos_col > (float) max_col) || (object.pos_col + (float) (object.sprite.horizontal_length) <= 0);
    bool out_of_bound_row = (object.pos_row > max_row) || (object.pos_row + (float) (object.sprite.vertical_length) <= 0);
    return out_of_bound_col || out_of_bound_row;
}


void render_sprite(const Sprite &sprite, int pos_row, int pos_col, int max_row, int max_col) {
    int current_row = pos_row;
    int sprite_index = 0;
    for (int row = 0; row < sprite.vertical_length; row++) {
        if ((current_row < 0) || (current_row >= max_row)) {
            ++current_row;
            continue;
        }
        // pos_col can be negative, so need to make sure we move cursor to correct area
        move(current_row, std::max(pos_col, 0));
        for (int col = 0; col < sprite.horizontal_length; col++) {
            int current_col = pos_col + col;
            // @todo: This is very STUPID, gotta rework later to optimize
            if ((current_col < 0) || (current_col >= max_col)) {
                sprite_index++;
                continue;
            }
            addch(sprite.sprite_buffer[sprite_index]);
            sprite_index++;
        }
        ++current_row;
    }
}

void update_position(GameObject &object) {
    object.velocity_col_per_tick += object.accelerate_col_per_tick;
    object.velocity_row_per_tick += object.accelerate_row_per_tick;
    object.pos_col += object.velocity_col_per_tick;
    object.pos_row += object.velocity_row_per_tick;
}

void read_sprite_from_file(const std::string filename, Sprite &out_sprite) {
    std::ifstream in_file(filename);
    std::string read_str;
    out_sprite.horizontal_length = 0;
    out_sprite.vertical_length = 0;
    out_sprite.sprite_buffer = "";
    while (std::getline(in_file, read_str)) {
        if (read_str.length() > out_sprite.horizontal_length) {
            out_sprite.horizontal_length = read_str.length();
        }
        out_sprite.vertical_length++;
    }
    in_file.clear();
    in_file.seekg(0);
    while (std::getline(in_file, read_str)) {
        while (read_str.length() < out_sprite.horizontal_length) {
            read_str.append(" ");
        }
        out_sprite.sprite_buffer.append(read_str);
    }
    in_file.close();
}

bool is_ticked(const std::chrono::system_clock::time_point last_tick_ts) {
    static const auto time_between_tick_milisecond = 1000 / FRAME_RATE_HZ;
    const auto current_ts = std::chrono::high_resolution_clock::now();
    if (std::chrono::duration_cast<std::chrono::milliseconds>(current_ts - last_tick_ts) < std::chrono::milliseconds(time_between_tick_milisecond)) {
        return false;
    }
    return true;
}

bool is_sample_time(const std::chrono::system_clock::time_point last_sampled_ts, int64_t sample_interval_ms) {
    const auto current_ts = std::chrono::high_resolution_clock::now();
    if (std::chrono::duration_cast<std::chrono::milliseconds>(current_ts - last_sampled_ts) 
        < std::chrono::milliseconds(sample_interval_ms)) {
        return false;
    }
    return true;
}


bool two_game_object_collide(const GameObject &object1, const GameObject &object2) {
    // It's simply a check whether 2 rectangles overlap
    bool col_collide;
    if (object1.pos_col < object2.pos_col) {
        col_collide = object1.pos_col + object1.sprite.horizontal_length > object2.pos_col;
    } else {
        col_collide = object2.pos_col + object2.sprite.horizontal_length > object1.pos_col;
    }
    bool row_collide;
    if (object1.pos_row < object2.pos_row) {
        row_collide = object1.pos_row + object1.sprite.vertical_length > object2.pos_row;
    } else {
        row_collide = object2.pos_row + object2.sprite.vertical_length > object1.pos_row;
    }
    if (col_collide && row_collide) {
        log_file << "object1.pos_col=" << object1.pos_col << "; object1.pos_row=" << object1.pos_row << "; object1.sprite.horizontal_length=" << object1.sprite.horizontal_length << "; object1.sprite.vertical_length" << object1.sprite.vertical_length << std::endl;
        log_file << "object2.pos_col=" << object2.pos_col << "; object2.pos_row=" << object2.pos_row << "; object2.sprite.horizontal_length=" << object2.sprite.horizontal_length << "; object2.sprite.vertical_length" << object2.sprite.vertical_length << std::endl;
    }
    return col_collide && row_collide;
}

void initialize_bird_game_object(GameObject &bird) {
    bird.pos_col = INITIAL_BIRD_COL;
    bird.pos_row = INITIAL_BIRD_ROW;
    bird.velocity_col_per_tick = 0;
    bird.velocity_row_per_tick = 0;
    bird.accelerate_row_per_tick = 0.05;
    bird.accelerate_col_per_tick = 0;
}


void initialize_pipe_object(GameObject &pipe) {
    // Yes, the macro is lying. Thi game is about a static bird and moving pipe...
    pipe.velocity_col_per_tick = -BIRD_VELOCITY;
    pipe.velocity_row_per_tick = 0;
    pipe.accelerate_row_per_tick = 0;
    pipe.accelerate_col_per_tick = 0;
    pipe.is_scored = false;
}


bool does_player_meet_game_over_condition(GameObject &bird, std::vector<std::unique_ptr<GameObject> > &pipe_objects, int max_row) {
    for (const auto &pipe: pipe_objects) {
        if (!two_game_object_collide(bird, *pipe)) {
            continue;
        }
        log_file << "Game over because collide with pipe object " << pipe.get() << "!" << std::endl;
        return true;
    }
    // Only game over if bird fall to ground
    if (bird.pos_row + (float) bird.sprite.vertical_length >= (float) max_row) {
        log_file    << "Game over because fall to ground with bird.pos_row=" << bird.pos_row 
                    << ", bird.sprite.vertical_length="<< bird.sprite.vertical_length
                    << ", max_row="<< max_row
                    << "!" << std::endl;
        return true;
    }
    return false;
}

void score_handling(GameState &game_state) {
    log_file << "score_handling..." << std::endl;
    for (const auto &pipe: game_state.pipe_objects) {
        if ((*pipe).is_scored) {
            continue;
        }
        float col_diff = std::abs((*game_state.player).pos_col - (*pipe).pos_col);
        log_file << "col_diff=" << col_diff << std::endl;
        if (col_diff > COLUMN_DIFF_TO_SCORE) {
            continue;
        }
        (*pipe).is_scored = true;
        game_state.score++;
    }
}

void spawn_pipe(GameState &game_state, int max_row, int max_col) {
    static bool is_asset_loaded = false;
    // Store 2 prototype pipe game object to be copied to game state
    // prototype_pipe_object[0] is normal pipe
    // prototype_pipe_object[1] is inverted pipe
    static GameObject prototype_pipe_object[2];
    if (!is_asset_loaded) {
        read_sprite_from_file("assets/pipe.txt", prototype_pipe_object[0].sprite);
        read_sprite_from_file("assets/pipe_inverted.txt", prototype_pipe_object[1].sprite);
        // Place normal pipe in the ground
        prototype_pipe_object[0].pos_col = max_col - prototype_pipe_object[0].sprite.horizontal_length;
        prototype_pipe_object[0].pos_row = max_row - prototype_pipe_object[0].sprite.vertical_length;
        initialize_pipe_object(prototype_pipe_object[0]);
        // Place normal pipe in the sky
        prototype_pipe_object[1].pos_col = max_col - prototype_pipe_object[1].sprite.horizontal_length;
        prototype_pipe_object[1].pos_row = 0;
        initialize_pipe_object(prototype_pipe_object[1]);
        is_asset_loaded = true;
    }
    const int choice = std::rand() % 2;
    std::unique_ptr<GameObject> copied_pipe = std::make_unique<GameObject>(prototype_pipe_object[choice]);
    game_state.pipe_objects.push_back(std::move(copied_pipe));
}

int main() {
    std::srand(std::time({}));
    std::unique_ptr<GameObject> bird_object = std::make_unique<GameObject>();
    read_sprite_from_file("assets/bird.txt", bird_object->sprite);
    initialize_bird_game_object(*bird_object);
    GameState global_state;
    global_state.score = 0;
    global_state.player = std::move(bird_object);
    bool is_game_over = false;
    int player_object_index = 0;
    initscr();
    cbreak();
    curs_set(0);
    move(0,0);
    printw("Press any button to continue...");
    getch();
    int microsecPerFrame = 1000000 / FRAME_RATE_HZ;
    int index = 0;
    int max_row, max_col;
    getmaxyx(stdscr, max_row, max_col);
    log_file << "max_row=" << max_row << "; max_col=" << max_col << std::endl;
    auto last_tick_ts = std::chrono::high_resolution_clock::now();
    auto last_sample_ts = last_tick_ts;
    auto spawn_tick = 0;
    int screen_rendered = 0;
    float average_fps = 0;
    for (;;) {
        if (is_game_over) {
            int c = getch();
            switch (c)
            {
            case 'r':
            case 'R':
                initialize_bird_game_object(*global_state.player);
                global_state.pipe_objects.clear();
                last_tick_ts = std::chrono::high_resolution_clock::now();
                global_state.score = 0;
                is_game_over = false;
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
            is_game_over = true;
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
