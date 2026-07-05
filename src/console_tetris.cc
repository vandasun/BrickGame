#include "console.h"

int main(void) {
  WIN_INIT(50);
  srand(time(NULL));
  print_overlay();
  game_loop();
  endwin();
  return 0;
}

void game_loop() {
  init_game_state();

  game_state *state = get_game_state();
  int signal = 0, temp_signal = 0;

  auto last_time = std::chrono::steady_clock::now();
  int delay = START_SPEAD_TETRIS;

  while (*state != EXIT_STATE) {
    auto current_time = std::chrono::steady_clock::now();
    auto elapsed_time = std::chrono::duration_cast<std::chrono::milliseconds>(
                            current_time - last_time)
                            .count();

    if (elapsed_time > delay) {
      userInput(get_signal(signal), 0);
      last_time = current_time;
      signal = 0;
    }

    if (*state == MOVING || *state == SHIFTING || *state == SPAWN) {
      GameInfo_t status = updateCurrentState();
      print_frame(status);
      delay = status.speed;
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(5));

    temp_signal = getch();
    if (temp_signal != ERR) signal = temp_signal;
  }
}

UserAction_t get_signal(int user_input) {
  UserAction_t rc;

  if (user_input == KEY_UP)
    rc = Up;
  else if (user_input == KEY_DOWN)
    rc = Down;
  else if (user_input == KEY_LEFT)
    rc = Left;
  else if (user_input == KEY_RIGHT)
    rc = Right;
  else if (user_input == ESCAPE)
    rc = Terminate;
  else if (user_input == ENTER_KEY)
    rc = Start;
  else if (user_input == ' ')
    rc = Pause;
  else if (user_input == 'a' || user_input == 'A')
    rc = Action;

  return rc;
}