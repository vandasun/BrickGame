#include "fsm.h"

void on_spawn_state(game_state *state, ALL_GameInfo_t *status) {
  update_figures(status);
  brickpos_init(status);
  *state = SHIFTING;
}

void on_start_state(UserAction_t sig, game_state *state) {
  ALL_GameInfo_t *status;
  switch (sig) {
    case Start:
      state_GameInfo();
      status = state_init();
      update_figures(status);
      on_spawn_state(state, status);
      break;
    case Terminate:
      *state = GAMEOVER;
      break;
    default:
      *state = START;
      break;
  }
}

void on_moving_state(UserAction_t sig, game_state *state,
                     ALL_GameInfo_t *status) {
  if (++status->tick % NUMBER_TICKS_BEFORE_SHIFT == 0) *state = SHIFTING;

  switch (sig) {
    case Down:
      if (movedown(status)) *state = ATTACHING;
      break;
    case Right:
      moveright(status);
      break;
    case Left:
      moveleft(status);
      break;
    case Action:
      turn(status);
      break;
    case Terminate:
      *state = GAMEOVER;
      break;
    case Pause:
      *state = PAUSE;
      status->pause = true;
      break;
    default:
      break;
  }
}

void on_shifting_state(game_state *state, ALL_GameInfo_t *status) {
  *state = MOVING;
  if (movedown(status)) *state = ATTACHING;
}

void on_pause_state(UserAction_t sig, game_state *state,
                    ALL_GameInfo_t *status) {
  switch (sig) {
    case Start:
    case Pause:
      status->pause = false;
      *state = SHIFTING;
      break;
    case Terminate:
      *state = GAMEOVER;
      break;
    default:
      break;
  }
}

void on_attaching_state(game_state *state, ALL_GameInfo_t *status) {
  *state = SPAWN;

  if (add_brick_to_map(status))
    *state = GAMEOVER;
  else {
    deleting_lines(status);
    on_spawn_state(state, status);
  }
}

void on_gameower_state(game_state *state, ALL_GameInfo_t *status) {
  update_record(status);
  free_all(status);
  *state = EXIT_STATE;
}

void userInput(UserAction_t action, bool hold) {
  (void)hold;
  ALL_GameInfo_t *status = ALL_creat_GameInfo();
  game_state *state = get_game_state();

  switch (*state) {
    case START:
      on_start_state(action, state);
      break;
    case SPAWN:
      on_spawn_state(state, status);
      break;
    case MOVING:
      on_moving_state(action, state, status);
      break;
    case SHIFTING:
      on_shifting_state(state, status);
      break;
    case PAUSE:
      on_pause_state(action, state, status);
      break;
    case ATTACHING:
      on_attaching_state(state, status);
      break;
    case GAMEOVER:
      on_gameower_state(state, status);
      break;
    default:
      break;
  }
}

void init_game_state() {
  game_state *state = get_game_state();
  *state = START;
}

game_state *get_game_state() {
  static game_state state;
  return &state;
}