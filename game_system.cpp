#include "game_system.h"
#include "game_configs.h"
#include "utils.h"

bool game_system::is_ticked(const std::chrono::system_clock::time_point last_tick_ts) {
    static const auto time_between_tick_milisecond = 1000 / FRAME_RATE_HZ;
    const auto current_ts = std::chrono::high_resolution_clock::now();
    if (std::chrono::duration_cast<std::chrono::milliseconds>(current_ts - last_tick_ts) < std::chrono::milliseconds(time_between_tick_milisecond)) {
        return false;
    }
    return true;
}


bool game_system::is_sample_time(const std::chrono::system_clock::time_point last_sampled_ts, int64_t sample_interval_ms) {
    const auto current_ts = std::chrono::high_resolution_clock::now();
    if (std::chrono::duration_cast<std::chrono::milliseconds>(current_ts - last_sampled_ts) 
        < std::chrono::milliseconds(sample_interval_ms)) {
        return false;
    }
    return true;
}

bool game_system::is_game_object_out_of_bound(const game_system::GameObject &object, int max_row, int max_col) {
    bool out_of_bound_col = (object.pos_col > (float) max_col) || (object.pos_col + (float) (object.sprite.horizontal_length) <= 0);
    bool out_of_bound_row = (object.pos_row > (float) max_row) || (object.pos_row + (float) (object.sprite.vertical_length) <= 0);
    return out_of_bound_col || out_of_bound_row;
}

void game_system::update_position(game_system::GameObject &object) {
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
