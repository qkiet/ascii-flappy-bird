#include "game_engine.h"
#include "game_configs.h"
#include "graphics.h"
#include "utils.h"
#include <ncurses.h>

#define DEBUG_TAG "game_system"


static void update_position(game_engine::GameObject &object);

void game_engine::init(game_engine::GameEngine &engine) {
    getmaxyx(stdscr, engine.max_row, engine.max_col);
    game_utils::log_file << "max_row=" << engine.max_row << "; max_col=" << engine.max_col << std::endl;
    engine.objects.clear();
}

void game_engine::set_motion_enable_or_not(GameEngine &engine, bool is_enabled) {
    engine.is_updating_motion = is_enabled;
}

std::vector<std::shared_ptr<game_engine::GameObject> >::const_iterator 
    game_engine::add_new_object(game_engine::GameEngine &engine, std::shared_ptr<game_engine::GameObject> &obj) {
    engine.objects.push_back(obj);
    game_utils::log_file << "obj=" << obj << "; obj_it=" << *(engine.objects.end() - 1) << std::endl;
    return engine.objects.end() - 1;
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

int game_engine::capture_input_character() {
    timeout(0);
    int c = getch();
    return c;
}

void game_engine::step(GameEngine &engine) {
    if (!engine.is_updating_motion) {
        return;
    }
    graphics::clear_screen();
    for (auto &obj: engine.objects) {
        update_position(*obj);
        graphics::render_sprite(obj->sprite, obj->pos_row, obj->pos_col, engine.max_row, engine.max_col);
    }
    graphics::flush_buffer_to_screen();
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
