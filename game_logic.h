#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H
#include "game_system.h"


extern bool two_game_object_collide(const GameObject &object1, const GameObject &object2);
extern void initialize_bird_game_object(GameObject &bird);
extern void initialize_pipe_object(GameObject &pipe);
extern void spawn_pipe(GameState &game_state, int max_row, int max_col);
extern bool does_player_meet_game_over_condition(GameObject &bird, std::vector<std::unique_ptr<GameObject> > &pipe_objects, int max_row);
extern void score_handling(GameState &game_state);

#endif
