#ifndef GAME_SYSTEM_H
#define GAME_SYSTEM_H
#include <chrono>
#include "game_system_types.h"

namespace game_system {
    extern bool is_ticked(const std::chrono::system_clock::time_point last_tick_ts);
    extern bool is_sample_time(const std::chrono::system_clock::time_point last_sampled_ts, int64_t sample_interval_ms);
    extern bool is_game_object_out_of_bound(const GameObject object, int max_row, int max_col);
    extern void update_position(GameObject &object);
    extern bool two_game_object_collide(const game_system::GameObject &object1, const game_system::GameObject &object2);
}

#endif
