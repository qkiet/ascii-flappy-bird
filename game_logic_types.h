#ifndef GAME_LOGIC_TYPES_H
#define GAME_LOGIC_TYPES_H

namespace game_logic {
    struct GameLogicState {
        bool player_want_to_jump;
        int score;
        bool is_game_over;
    };
}

#endif
