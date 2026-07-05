#ifndef FSM_H
#define FSM_H

#include "BrickGame_backend.h"
#include "object_processing.h"

void userInput(UserAction_t action, bool hold);
game_state *get_game_state();
void init_game_state();

// GameInfo_t updateCurrentState();
#endif