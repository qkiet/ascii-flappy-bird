#ifndef GAME_SYSTEM_H
#define GAME_SYSTEM_H
#include <chrono>
#include "game_system_types.h"

namespace game_system {
    bool is_ticked(const std::chrono::system_clock::time_point last_tick_ts);
    bool is_sample_time(const std::chrono::system_clock::time_point last_sampled_ts, int64_t sample_interval_ms);
    bool is_game_object_out_of_bound(const GameObject &object, int max_row, int max_col);
    void update_position(GameObject &object);
    bool two_game_object_collide(const game_system::GameObject &object1, const game_system::GameObject &object2);
}

#endif
