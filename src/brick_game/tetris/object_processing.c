#include "object_processing.h"

int **init_memory(size_t row, size_t cols) {
  int **empty_brick = (int **)calloc(row, sizeof(int *));
  for (size_t i = 0; i < row; i++)
    empty_brick[i] = (int *)calloc(cols, sizeof(int));
  return empty_brick;
}

ALL_GameInfo_t *ALL_creat_GameInfo() {
  static ALL_GameInfo_t status;
  return &status;
}

ALL_GameInfo_t *state_init() {
  ALL_GameInfo_t *status = ALL_creat_GameInfo();

  status->field = init_memory(ROWS_MAP, COLS_MAP);
  status->brick = init_memory(5, 4);
  status->next = init_memory(5, 4);

  status->score = 0;
  status->level = 0;
  status->speed = START_SPEAD_TETRIS;
  status->pause = FALSE;
  status->tick = 0;

  FILE *file = fopen(TETRIS_RECORD_RECORD, "r");
  fscanf(file, "%d", &status->high_score);
  fclose(file);
  return status;
}

GameInfo_t *creat_GameInfo() {
  static GameInfo_t state;
  return &state;
}

void state_GameInfo() {
  GameInfo_t *state = creat_GameInfo();
  state->field = init_memory(ROWS_MAP, COLS_MAP);
  state->next = init_memory(2, 4);
}

GameInfo_t updateCurrentState() {
  ALL_GameInfo_t status = *ALL_creat_GameInfo();
  GameInfo_t state = *creat_GameInfo();

  for (int i = 0; i < ROWS_MAP; i++)
    for (int j = 0; j < COLS_MAP; j++) state.field[i][j] = status.field[i][j];

  for (int i = 0; i < status.brick[0][0]; i++)
    for (int j = 0; j < status.brick[0][0]; j++)
      if (status.brick[i + 1][j] && status.y - i >= 0)
        state.field[status.y - i][status.x + j] = 1;

  // for (int i = 1; i >= 0; i--)
  for (int i = 0; i < 2; i++)
    for (int j = 0; j < 4; j++)
      state.next[i][j] = status.next[-i + 2 + (status.next[0][0] != 2)][j];

  state.score = status.score;
  state.high_score = status.high_score;
  state.level = status.level;
  state.speed = status.speed;
  state.pause = status.pause;

  return state;
}

void update_record(ALL_GameInfo_t *status) {
  FILE *file = fopen(TETRIS_RECORD_RECORD, "w");
  fprintf(file, "%d", status->high_score);
  fclose(file);
}

void free_arr(int **arr, int nam_row) {
  for (int i = 0; i < nam_row; i++) free(arr[i]);
  free(arr);
}

void free_all(ALL_GameInfo_t *status) {
  free_arr(status->field, ROWS_MAP);
  free_arr(status->brick, 5);
  free_arr(status->next, 5);

  GameInfo_t *state = creat_GameInfo();
  free_arr(state->field, ROWS_MAP);
  free_arr(state->next, 2);
}
