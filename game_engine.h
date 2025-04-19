#ifndef GAME_SYSTEM_H
#define GAME_SYSTEM_H
#include <chrono>
#include "game_engine_types.h"

namespace game_engine {
    void init(GameEngine &engine);
    void add_new_object(GameEngine &engine, std::shared_ptr<game_engine::GameObject> &obj);
    bool is_ticked(const GameEngine &engine);
    void reset_tick(GameEngine &engine);
    bool is_sample_time(const std::chrono::system_clock::time_point last_sampled_ts, int64_t sample_interval_ms);
    bool is_game_object_out_of_screen(const GameObject &obj, int max_row, int max_col);
    void update_game_state(GameEngine &engine);
    void cleanup_game_state(GameEngine &engine);
    bool two_game_object_collide(const GameObject &obj1, const GameObject &obj2);
}

#endif
