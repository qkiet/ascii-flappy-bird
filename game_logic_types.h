#ifndef GAME_LOGIC_TYPES_H
#define GAME_LOGIC_TYPES_H
#include <memory>
#include "game_engine_types.h"

namespace game_logic {
    enum GameState {
        WAIT_TO_START,
        PLAYING,
        GAME_OVER,
    };

    struct PipeObject {
        std::shared_ptr<game_engine::GameObject> game_obj;
        bool is_scored;
    };

    struct PlayerObject {
        std::shared_ptr<game_engine::GameObject> game_obj;
        bool player_want_to_jump;
    };

    struct GameLogicController {
        int score;
        GameState state;
        int pipe_spawn_tick;
        std::unique_ptr<PlayerObject> player;
        std::vector<std::unique_ptr<PipeObject> > pipe_objects;
    };
}

#endif
