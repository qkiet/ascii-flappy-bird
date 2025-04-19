#ifndef GAME_SYSTEM_H
#define GAME_SYSTEM_H
#include <chrono>
#include "game_engine_types.h"

namespace game_engine {
    void init(GameEngine &game_state);
    void add_new_object(GameEngine &game_state, std::shared_ptr<game_engine::GameObject> &game_object);
    bool is_ticked(const GameEngine &game_state);
    void reset_tick(GameEngine &game_state);
    bool is_sample_time(const std::chrono::system_clock::time_point last_sampled_ts, int64_t sample_interval_ms);
    bool is_game_object_out_of_screen(const GameObject &object, int max_row, int max_col);
    void update_game_state(GameEngine &game_state);
    void cleanup_game_state(GameEngine &game_state);
    bool two_game_object_collide(const GameObject &object1, const GameObject &object2);
}

#endif
