#include "game_engine.h"
#include "game_configs.h"
#include "graphics.h"
#include "utils.h"
#include <ncurses.h>

#define DEBUG_TAG "game_system"


static void update_position(game_engine::GameObject &object);

void game_engine::init(game_engine::GameEngine &engine) {
    getmaxyx(stdscr, engine.max_row, engine.max_col);
    engine.stop_update = false;
    game_utils::log_file << "max_row=" << engine.max_row << "; max_col=" << engine.max_col << std::endl;
    engine.objects.clear();
}

void game_engine::add_new_object(game_engine::GameEngine &engine, std::shared_ptr<game_engine::GameObject> &obj) {
    engine.objects.push_back(std::move(obj));
}

bool game_engine::is_ticked(const game_engine::GameEngine &engine) {
    static const auto time_between_tick_milisecond = 1000 / FRAME_RATE_HZ;
    const auto current_ts = std::chrono::high_resolution_clock::now();
    if (std::chrono::duration_cast<std::chrono::milliseconds>(current_ts - engine.last_tick_ts) < std::chrono::milliseconds(time_between_tick_milisecond)) {
        return false;
    }
    return true;
}

void game_engine::reset_tick(game_engine::GameEngine &engine) {
    engine.last_tick_ts = std::chrono::high_resolution_clock::now();
}


bool game_engine::is_sample_time(const std::chrono::system_clock::time_point last_sampled_ts, int64_t sample_interval_ms) {
    const auto current_ts = std::chrono::high_resolution_clock::now();
    if (std::chrono::duration_cast<std::chrono::milliseconds>(current_ts - last_sampled_ts) 
        < std::chrono::milliseconds(sample_interval_ms)) {
        return false;
    }
    return true;
}

bool game_engine::is_game_object_out_of_screen(const game_engine::GameObject &obj, int max_row, int max_col) {
    bool out_of_bound_col = (obj.pos_col > (float) max_col) || (obj.pos_col + (float) (obj.sprite.horizontal_length) <= 0);
    bool out_of_bound_row = (obj.pos_row > (float) max_row) || (obj.pos_row + (float) (obj.sprite.vertical_length) <= 0);
    return out_of_bound_col || out_of_bound_row;
}

void game_engine::update_game_state(game_engine::GameEngine &engine) {
    if (engine.stop_update) {
        return;
    }
    for (auto &obj: engine.objects) {
        game_utils::log_file << DEBUG_TAG << " obj" << obj << " ; pos_row=" << obj->pos_row << " ; pos_col=" << obj->pos_col << std::endl;
        update_position(*obj);
        graphics::render_sprite(obj->sprite, obj->pos_row, obj->pos_col, engine.max_row, engine.max_col);
    }
}

// @todo: we should really not use this function, let clean up game objects on the fly instead of putting
// it like this
void game_engine::cleanup_game_state(game_engine::GameEngine &engine) {
    // Split pipe and player handling into 2 section because player need special handling
    std::vector<std::vector<std::shared_ptr<game_engine::GameObject> >::const_iterator > delete_its;
    for (auto it = engine.objects.begin(); it != engine.objects.end(); it++) {
        if (game_engine::is_game_object_out_of_screen(**it, engine.max_row, engine.max_col)) {
            game_utils::log_file << "out of bound! " << std::endl;
            delete_its.push_back(it);
        }
    }
    for (auto it: delete_its) {
        engine.objects.erase(it);
    }
}

static void update_position(game_engine::GameObject &obj) {
    obj.velocity_col_per_tick += obj.accelerate_col_per_tick;
    obj.velocity_row_per_tick += obj.accelerate_row_per_tick;
    obj.pos_col += obj.velocity_col_per_tick;
    obj.pos_row += obj.velocity_row_per_tick;
}

bool game_engine::two_game_object_collide(const game_engine::GameObject &obj1, const game_engine::GameObject &obj2) {
    // It's simply a check whether 2 rectangles overlap
    bool col_collide;
    if (obj1.pos_col < obj2.pos_col) {
        col_collide = obj1.pos_col + obj1.sprite.horizontal_length > obj2.pos_col;
    } else {
        col_collide = obj2.pos_col + obj2.sprite.horizontal_length > obj1.pos_col;
    }
    bool row_collide;
    if (obj1.pos_row < obj2.pos_row) {
        row_collide = obj1.pos_row + obj1.sprite.vertical_length > obj2.pos_row;
    } else {
        row_collide = obj2.pos_row + obj2.sprite.vertical_length > obj1.pos_row;
    }
    if (col_collide && row_collide) {
        game_utils::log_file << "obj1.pos_col=" << obj1.pos_col << "; obj1.pos_row=" << obj1.pos_row << "; obj1.sprite.horizontal_length=" << obj1.sprite.horizontal_length << "; obj1.sprite.vertical_length" << obj1.sprite.vertical_length << std::endl;
        game_utils::log_file << "obj2.pos_col=" << obj2.pos_col << "; obj2.pos_row=" << obj2.pos_row << "; obj2.sprite.horizontal_length=" << obj2.sprite.horizontal_length << "; obj2.sprite.vertical_length" << obj2.sprite.vertical_length << std::endl;
    }
    return col_collide && row_collide;
}
