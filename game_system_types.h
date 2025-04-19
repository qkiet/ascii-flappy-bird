#ifndef GAME_SYSTEM_TYPES_H
#define GAME_SYSTEM_TYPES_H
#include <string>
#include <memory>
#include <vector>
#include "graphics_types.h"

namespace game_system {
    struct GameObject {
        graphics::Sprite sprite;
        float pos_row;
        float pos_col;
        float velocity_row_per_tick;
        float velocity_col_per_tick;
        float accelerate_row_per_tick;
        float accelerate_col_per_tick;
        bool is_scored; // only pipe object need this
    };


    struct GameState {
        std::unique_ptr<GameObject> player;
        std::vector<std::unique_ptr<GameObject> > pipe_objects;
        int score;
    };
}

#endif
