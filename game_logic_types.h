#ifndef GAME_LOGIC_TYPES_H
#define GAME_LOGIC_TYPES_H
#include <memory>
#include "game_system_types.h"

namespace game_logic {
    struct PipeObject {
        std::shared_ptr<game_system::GameObject> game_state_obj;
        bool is_scored;
    };

    struct PlayerObject {
        std::shared_ptr<game_system::GameObject> game_state_obj;
        bool player_want_to_jump;
    };

    struct GameLogicState {
        int score;
        bool is_game_over;
        std::unique_ptr<PlayerObject> player;
        std::vector<std::unique_ptr<PipeObject> > pipe_objects;
    };
}

#endif
