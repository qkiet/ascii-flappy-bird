#ifndef GAME_SYSTEM_TYPES_H
#define GAME_SYSTEM_TYPES_H
#include <string>
#include <memory>
#include <vector>
#include <chrono>
#include "graphics_types.h"
#include <list>
#include "utils.h"

namespace game_engine {
    struct GameObject {
        graphics::Sprite sprite;
        bool allow_out_of_screen;
        float pos_row;
        float pos_col;
        float velocity_row_per_tick;
        float velocity_col_per_tick;
        float accelerate_row_per_tick;
        float accelerate_col_per_tick;
    };

    struct GameEngine {
        int max_row;
        int max_col;
        bool is_updating_motion;
        std::chrono::system_clock::time_point last_tick_ts;
        std::vector<std::shared_ptr<GameObject> > objects;
    };
}

#endif
