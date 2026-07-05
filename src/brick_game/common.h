#ifndef COMMON_H
#define COMMON_H

#include <cstdint>

#define START_SPEAD_SNAKE 300
#define START_SPEAD_TETRIS 50

#define ESCAPE 27
#define ENTER_KEY 10

#define SNAKE_RECORD_RECORD "record_snake.txt"
#define TETRIS_RECORD_RECORD "record_tetris.txt"

#define ROWS_MAP 20
#define COLS_MAP 10

typedef enum {
  START = 0,
  SPAWN,
  MOVING,
  SHIFTING,
  ATTACHING,
  GAMEOVER,
  PAUSE,
  EXIT_STATE,
  NOSIG
} game_state;

typedef enum {
  Start,
  Pause,
  Terminate,
  Left,
  Right,
  Up,
  Down,
  Action,
  Nosig
} UserAction_t;

typedef struct {
  int **field;
  int **next;
  int score;
  int high_score;
  int level;
  int speed;
  int pause;
} GameInfo_t;

void userInput(UserAction_t action, bool hold);
game_state *get_game_state();
void init_game_state();
GameInfo_t updateCurrentState();

#endif  // COMMON_H