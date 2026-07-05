#ifndef OBJECT_PROCESSING_H
#define OBJECT_PROCESSING_H

#include <time.h>

#include <iostream>
#include <list>

#include "../common.h"
// #include "defines.h"
namespace my {

#define X_APPLE_START 7
#define Y_APPLE_START 10

typedef enum { UP = 0, DOUN, LEFT, RIGHT } direction;

class Snake_game {
 private:
  class coordinate {
    int x;
    int y;
    coordinate() : x(0), y(0) {}
    coordinate(int x_, int y_) : x(x_), y(y_) {}
    friend class Snake_game;
  };
  coordinate apple;

  std::list<coordinate> snake;
  direction snake_direction;

  int score;
  int high_score;
  int level;
  int speed;
  int pause;

  int check_collisio(int new_segment_x, int new_segment_y);
  int shift_snake();

  void update_score();
  void update_speed();
  void update_record();
  void Snake_game_clear();

 public:
  void add_segment_back(int x, int y) { snake.push_back(coordinate(x, y)); }
  void pop_segment_back() { snake.pop_back(); }
  void add_segment_front(int x, int y) { snake.push_front(coordinate(x, y)); }
  void update_apple();

  GameInfo_t updateCurrentsnakeState();

  Snake_game() {};
  void S_ALL_game_GameInfo();
  ~Snake_game() {}

  void on_gameower_state(game_state *state);
  void on_moving_state(UserAction_t sig, game_state *state);
  void on_pause_state(UserAction_t sig, game_state *state);
  void on_start_state(UserAction_t sig, game_state *state);
};

Snake_game *ALL_creat_GameInfo();
void S_game_GameInfo();

void free_all();
}  // namespace my
#endif
