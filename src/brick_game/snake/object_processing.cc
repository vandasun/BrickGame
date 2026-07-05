#include "object_processing.h"

#include <iostream>
#include <string>
namespace my {

GameInfo_t *creat_GameInfo();

int **init_memory(size_t row, size_t cols) {
  int **arr = (int **)calloc(row, sizeof(int *));
  for (size_t i = 0; i < row; i++) arr[i] = (int *)calloc(cols, sizeof(int));
  return arr;
}

void free_arr(int **arr, int nam_row) {
  for (int i = 0; i < nam_row; i++) free(arr[i]);
  free(arr);
}

void free_all() {
  GameInfo_t *S_game = creat_GameInfo();
  free_arr(S_game->field, ROWS_MAP);
  free_arr(S_game->next, 2);
}

GameInfo_t *creat_GameInfo() {
  static GameInfo_t S_game;
  return &S_game;
}

void S_game_GameInfo() {
  GameInfo_t *S_game = creat_GameInfo();
  S_game->field = init_memory(ROWS_MAP, COLS_MAP);
  S_game->next = init_memory(2, 4);
}

Snake_game *ALL_creat_GameInfo() {
  static Snake_game S_game;
  return &S_game;
}

GameInfo_t Snake_game::updateCurrentsnakeState() {
  GameInfo_t res = *creat_GameInfo();

  for (size_t i = 0; i < ROWS_MAP; i++)
    for (size_t j = 0; j < COLS_MAP; j++) res.field[i][j] = 0;

  for (const auto &segment : snake) res.field[segment.y][segment.x] = 1;

  res.field[apple.y][apple.x] = 1;

  res.score = score;
  res.high_score = high_score;
  res.level = level;
  res.speed = speed;
  res.pause = pause;

  return res;
}

void Snake_game::update_record() {
  FILE *file = fopen(SNAKE_RECORD_RECORD, "w");
  fprintf(file, "%d", this->high_score);
  fclose(file);
}

void Snake_game::S_ALL_game_GameInfo() {
  apple.x = X_APPLE_START;
  apple.y = Y_APPLE_START;

  score = 0;
  level = 0;
  speed = START_SPEAD_SNAKE;
  pause = false;
  this->add_segment_back(3, 8);
  this->add_segment_back(3, 9);
  this->add_segment_back(3, 10);
  this->add_segment_back(3, 11);

  FILE *file = fopen(SNAKE_RECORD_RECORD, "r");
  fscanf(file, "%d", &high_score);
  fclose(file);
}

void Snake_game::Snake_game_clear() {
  apple.x = X_APPLE_START;
  apple.y = Y_APPLE_START;

  score = 0;
  level = 0;
  speed = START_SPEAD_SNAKE;
  pause = false;

  snake.clear();
}

void Snake_game::update_apple() {
  int new_apple_pose = rand() % (ROWS_MAP * COLS_MAP - snake.size());

  int temp_field[ROWS_MAP][COLS_MAP] = {0};

  for (const auto &segment : snake) temp_field[segment.y][segment.x] = 1;

  int cout = 0;

  for (int i = 0; i <= new_apple_pose + cout; ++i)
    cout += temp_field[i / COLS_MAP][i % COLS_MAP];

  apple.y = (new_apple_pose + cout) / COLS_MAP;
  apple.x = (new_apple_pose + cout) % COLS_MAP;
}

int Snake_game::check_collisio(int new_segment_x, int new_segment_y) {
  int flag = new_segment_x < 0 || new_segment_y < 0 ||
             new_segment_x >= COLS_MAP || new_segment_y >= ROWS_MAP;

  if (!flag)
    for (const auto &segment : snake)
      if (segment.x == new_segment_x && segment.y == new_segment_y) {
        flag = 1;
        break;
      }

  return flag;
}

void Snake_game::update_score() {
  score += 1;
  if (score > high_score) high_score = score;
  level = score / 5;
  if (level > 10) level = 10;
  update_speed();
}

void Snake_game::update_speed() { speed = START_SPEAD_SNAKE - level * 4; }

int Snake_game::shift_snake() {
  int new_segment_x =
      snake.front().x - (snake_direction == LEFT) + (snake_direction == RIGHT);
  int new_segment_y =
      snake.front().y - (snake_direction == UP) + (snake_direction == DOUN);

  int flag = 0;

  if (check_collisio(new_segment_x, new_segment_y))
    flag = 1;
  else {
    add_segment_front(new_segment_x, new_segment_y);
    if (new_segment_x == apple.x && new_segment_y == apple.y) {
      update_score();
      if (snake.size() == 200)
        flag = 1;
      else
        update_apple();
    } else {
      pop_segment_back();
    }
  }

  return flag;
}

}  // namespace my

GameInfo_t updateCurrentState() {
  my::Snake_game S_game = *my::ALL_creat_GameInfo();
  return S_game.updateCurrentsnakeState();
};