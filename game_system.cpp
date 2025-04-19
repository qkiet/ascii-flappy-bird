#include "game_system.h"
#include "game_configs.h"
#include "graphics.h"
#include "utils.h"
#include <ncurses.h>

#define DEBUG_TAG "game_system"


static void update_position(game_system::GameObject &object);

void game_system::init_game_state(game_system::GameState &game_state) {
    getmaxyx(stdscr, game_state.max_row, game_state.max_col);
    game_state.stop_update = false;
    game_utils::log_file << "max_row=" << game_state.max_row << "; max_col=" << game_state.max_col << std::endl;
    game_state.objects.clear();
}

void game_system::add_new_object(game_system::GameState &game_state, std::shared_ptr<game_system::GameObject> &game_object) {
    game_state.objects.push_back(std::move(game_object));
}

bool game_system::is_ticked(const game_system::GameState &game_state) {
    static const auto time_between_tick_milisecond = 1000 / FRAME_RATE_HZ;
    const auto current_ts = std::chrono::high_resolution_clock::now();
    if (std::chrono::duration_cast<std::chrono::milliseconds>(current_ts - game_state.last_tick_ts) < std::chrono::milliseconds(time_between_tick_milisecond)) {
        return false;
    }
    return true;
}

void game_system::reset_tick(game_system::GameState &game_state) {
    game_state.last_tick_ts = std::chrono::high_resolution_clock::now();
}


bool game_system::is_sample_time(const std::chrono::system_clock::time_point last_sampled_ts, int64_t sample_interval_ms) {
    const auto current_ts = std::chrono::high_resolution_clock::now();
    if (std::chrono::duration_cast<std::chrono::milliseconds>(current_ts - last_sampled_ts) 
        < std::chrono::milliseconds(sample_interval_ms)) {
        return false;
    }
    return true;
}

bool game_system::is_game_object_out_of_screen(const game_system::GameObject &object, int max_row, int max_col) {
    bool out_of_bound_col = (object.pos_col > (float) max_col) || (object.pos_col + (float) (object.sprite.horizontal_length) <= 0);
    bool out_of_bound_row = (object.pos_row > (float) max_row) || (object.pos_row + (float) (object.sprite.vertical_length) <= 0);
    return out_of_bound_col || out_of_bound_row;
}

void game_system::update_game_state(game_system::GameState &game_state) {
    if (game_state.stop_update) {
        return;
    }
    for (auto &obj: game_state.objects) {
        game_utils::log_file << DEBUG_TAG << " obj" << obj << " ; pos_row=" << obj->pos_row << " ; pos_col=" << obj->pos_col << std::endl;
        update_position(*obj);
        graphics::render_sprite(obj->sprite, obj->pos_row, obj->pos_col, game_state.max_row, game_state.max_col);
    }
}

// @todo: we should really not use this function, let clean up game objects on the fly instead of putting
// it like this
void game_system::cleanup_game_state(game_system::GameState &game_state) {
    // Split pipe and player handling into 2 section because player need special handling
    std::vector<std::vector<std::shared_ptr<game_system::GameObject> >::const_iterator > delete_its;
    for (auto it = game_state.objects.begin(); it != game_state.objects.end(); it++) {
        if (game_system::is_game_object_out_of_screen(**it, game_state.max_row, game_state.max_col)) {
            game_utils::log_file << "out of bound! " << std::endl;
            delete_its.push_back(it);
        }
    }
    for (auto it: delete_its) {
        game_state.objects.erase(it);
    }
}

static void update_position(game_system::GameObject &object) {
    object.velocity_col_per_tick += object.accelerate_col_per_tick;
    object.velocity_row_per_tick += object.accelerate_row_per_tick;
    object.pos_col += object.velocity_col_per_tick;
    object.pos_row += object.velocity_row_per_tick;
}

bool game_system::two_game_object_collide(const game_system::GameObject &object1, const game_system::GameObject &object2) {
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
        game_utils::log_file << "object1.pos_col=" << object1.pos_col << "; object1.pos_row=" << object1.pos_row << "; object1.sprite.horizontal_length=" << object1.sprite.horizontal_length << "; object1.sprite.vertical_length" << object1.sprite.vertical_length << std::endl;
        game_utils::log_file << "object2.pos_col=" << object2.pos_col << "; object2.pos_row=" << object2.pos_row << "; object2.sprite.horizontal_length=" << object2.sprite.horizontal_length << "; object2.sprite.vertical_length" << object2.sprite.vertical_length << std::endl;
    }
    return col_collide && row_collide;
}
