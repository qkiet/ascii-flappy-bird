#ifndef GAME_SYSTEM_H
#define GAME_SYSTEM_H
#include <chrono>
#include "game_engine_types.h"

namespace game_engine {
    void init(GameEngine &engine);
    std::vector<std::shared_ptr<game_engine::GameObject> >::const_iterator 
        add_new_object(GameEngine &engine, std::shared_ptr<game_engine::GameObject> &obj);
    void remove_obj(GameEngine &engine, std::vector<std::shared_ptr<game_engine::GameObject> > &objs);
    void set_motion_enable_or_not(GameEngine &engine, bool is_enabled);
    bool is_ticked(const GameEngine &engine);
    void reset_tick(GameEngine &engine);
    bool is_sample_time(const std::chrono::system_clock::time_point last_sampled_ts, int64_t sample_interval_ms);
    bool is_game_object_out_of_screen(const GameObject &obj, int max_row, int max_col);
    int capture_input_character();
    void step(GameEngine &engine);
    // void cleanup_game_state(GameEngine &engine);
    void remove_game_obj(GameEngine engine, std::shared_ptr<GameObject> &obj);
    bool two_game_object_collide(const GameObject &obj1, const GameObject &obj2);
}

#endif
