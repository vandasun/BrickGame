#include "BrickGame_backend.h"

void brickpos_init(ALL_GameInfo_t *status) {
  status->x = BRICKStart_X + (status->brick[0][0] == 2 ? 1 : 0);
  status->y = BRICKStart_Y + (status->brick[0][0] == 4 ? 2 : 0);
}

void generation_bricks(int **brick) {
  for (int i = 0; i < 4; i++)
    for (int j = 0; j < 4; j++) brick[i + 1][j] = 0;

  switch (rand() % 7 + 1) {
    case 1:
      BRICK_1
      break;
    case 2:
      BRICK_2
      break;
    case 3:
      BRICK_3
      break;
    case 4:
      BRICK_4
      break;
    case 5:
      BRICK_5
      break;
    case 6:
      BRICK_6
      break;
    case 7:
      BRICK_7
      break;
    default:
      break;
  }
}

void update_figures(ALL_GameInfo_t *status) {
  int **temp = status->brick;
  status->brick = status->next;
  status->next = temp;
  generation_bricks(status->next);
}

void turn_L(ALL_GameInfo_t *status) {
  int temp, size = status->brick[0][0];
  for (int i = 0; i < size / 2; i++) {
    for (int j = i; j < size - i - 1; j++) {
      temp = status->brick[i + 1][j];
      status->brick[i + 1][j] = status->brick[size - j][i];
      status->brick[size - 1 - j + 1][i] =
          status->brick[size - i][size - 1 - j];
      status->brick[size - i][size - 1 - j] =
          status->brick[j + 1][size - 1 - i];
      status->brick[j + 1][size - 1 - i] = temp;
    }
  }
}

void turn(ALL_GameInfo_t *status) {
  turn_L(status);
  if (check_collision(status)) {
    turn_L(status);
    turn_L(status);
    turn_L(status);
  }
}

void moveright(ALL_GameInfo_t *status) {
  status->x++;
  if (check_collision(status)) status->x--;
}

void moveleft(ALL_GameInfo_t *status) {
  status->x--;
  if (check_collision(status)) status->x++;
}

int movedown(ALL_GameInfo_t *status) {
  int flag = 0;
  status->y++;
  if (check_collision(status)) {
    flag = 1;
    status->y--;
  }
  return flag;
}

int check_collision(ALL_GameInfo_t *status) {
  int flag = 0;
  for (int i = 0; i < status->brick[0][0]; i++)
    for (int j = 0; j < status->brick[0][0]; j++) {
      if ((status->brick[i + 1][j] &&
           (status->x + j < 0 || status->x + j >= COLS_MAP)) ||
          (status->brick[i + 1][j] && status->y - i >= 0 &&
           (status->y - i >= ROWS_MAP ||
            status->field[status->y - i][status->x + j]))) {
        flag = 1;
        break;
      }
    }

  return flag;
}

int add_brick_to_map(ALL_GameInfo_t *status) {
  int flag = 0;
  for (int i = 0; !flag && i < status->brick[0][0]; i++)
    for (int j = 0; j < status->brick[0][0]; j++) {
      if (status->brick[i + 1][j] && status->y - i < 0) {
        flag = 1;
        break;
      }
      if (status->brick[i + 1][j]) {
        status->field[status->y - i][status->x + j] += status->brick[i + 1][j];
      }
    }
  return flag;
}

int zero_row_check(int *A) {
  for (int j = 0; j < COLS_MAP; j++)
    if (A[j] == 0) return 0;
  return 1;
}

void shift_line_up(ALL_GameInfo_t *status, int emp_line_num) {
  for (int i = emp_line_num; i > 1; i--) {
    int *temp = status->field[i - 1];
    status->field[i - 1] = status->field[i];
    status->field[i] = temp;
  }
}

void add_score(ALL_GameInfo_t *status, int nam_lines) {
  switch (nam_lines) {
    case 1:
      status->score += 100;
      break;
    case 2:
      status->score += 300;
      break;
    case 3:
      status->score += 700;
      break;
    case 4:
      status->score += 1500;
      break;
    default:
      break;
  }
  if (status->score > status->high_score) status->high_score = status->score;
}

void update_lv(ALL_GameInfo_t *status) {
  status->level = status->score / 600;
  if (status->level > 10) status->level = 10;
  status->speed = START_SPEAD_TETRIS - status->level * 4;
}

void deleting_lines(ALL_GameInfo_t *status) {
  int num_of_remov_lines = status->y + 1;
  int num_of_score_lines = 0;

  for (int i = -1; i <= status->next[0][0] + 1; ++i, --num_of_remov_lines) {
    if (num_of_remov_lines >= ROWS_MAP) continue;
    if (num_of_remov_lines < 0) break;
    if (zero_row_check(status->field[num_of_remov_lines])) {
      for (int j = 0; j < COLS_MAP; ++j)
        status->field[num_of_remov_lines][j] = 0;

      shift_line_up(status, num_of_remov_lines);
      ++num_of_score_lines;
      ++num_of_remov_lines;
    }
  }
  add_score(status, num_of_score_lines);
  if (status->level < 10) update_lv(status);
}
