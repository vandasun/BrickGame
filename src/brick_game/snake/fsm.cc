#include "fsm.h"
// #include "../common.h"
namespace my {

void Snake_game::on_start_state(UserAction_t sig, game_state *state) {
  switch (sig) {
    case Start:
      S_game_GameInfo();
      S_ALL_game_GameInfo();
      *state = MOVING;
      break;
    case Terminate:
      *state = EXIT_STATE;
      break;
    default:
      *state = START;
      break;
  }
}

void Snake_game::on_moving_state(UserAction_t sig, game_state *state) {
  update_speed();
  switch (sig) {
    case Up:
      if (snake_direction != DOUN) snake_direction = UP;
      break;
    case Right:
      if (snake_direction != LEFT) snake_direction = RIGHT;
      break;
    case Left:
      if (snake_direction != RIGHT) snake_direction = LEFT;
      break;
    case Down:
      if (snake_direction != UP) snake_direction = DOUN;
      break;
    case Action:
      speed = 100;
      break;
    case Terminate:
      *state = GAMEOVER;
      break;
    case Pause:
      *state = PAUSE;
      pause = true;
      break;
    default:
      break;
  }
  if (pause != true)
    if (shift_snake()) *state = GAMEOVER;
}

void Snake_game::on_pause_state(UserAction_t sig, game_state *state) {
  switch (sig) {
    case Start:
    case Pause:
      pause = false;
      *state = MOVING;
      break;
    case Terminate:
      *state = GAMEOVER;
      break;
    default:
      break;
  }
}

void Snake_game::on_gameower_state(game_state *state) {
  update_record();
  Snake_game_clear();
  free_all();
  *state = EXIT_STATE;
}

}  // namespace my

void userInput(UserAction_t action, bool hold) {
  (void)hold;
  my::Snake_game *S_game = my::ALL_creat_GameInfo();
  game_state *state = get_game_state();

  switch (*state) {
    case START:
      S_game->on_start_state(action, state);
      break;
    case MOVING:
      S_game->on_moving_state(action, state);
      break;
    case PAUSE:
      S_game->on_pause_state(action, state);
      break;
    case GAMEOVER:
      S_game->on_gameower_state(state);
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
