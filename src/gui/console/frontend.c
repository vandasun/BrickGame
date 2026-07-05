#include "BrickGame_frontend.h"

void print_rectangle(int top_y, int bottom_y, int left_x, int right_x);

void print_next(GameInfo_t status);
void print_stats(GameInfo_t status);
void print_fild(GameInfo_t status);

void print_block(int i, int j);
void clear_block(int i, int j);

void print_overlay(void) {
  print_rectangle(0, BOARD_N + 1, 0, BOARD_M + 1);
  print_rectangle(0, BOARD_N + 1, BOARD_M + 2, BOARD_M + HUD_WIDTH + 3);

  print_rectangle(2, ROWS_MAP + 3, (BOARD_M - COLS_MAP * 2) / 2,
                  (BOARD_M - COLS_MAP * 2) / 2 + COLS_MAP * 2 + 1);

  print_rectangle(1, 4, BOARD_M + 3, BOARD_M + HUD_WIDTH + 2);
  print_rectangle(5, 8, BOARD_M + 3, BOARD_M + HUD_WIDTH + 2);
  print_rectangle(9, 12, BOARD_M + 3, BOARD_M + HUD_WIDTH + 2);
  print_rectangle(13, 17, BOARD_M + 3, BOARD_M + HUD_WIDTH + 2);

  MVPRINTW(2, BOARD_M + 5, "RECORD");
  MVPRINTW(6, BOARD_M + 5, "SCORE");
  MVPRINTW(10, BOARD_M + 5, "LEVEL");
  MVPRINTW(14, BOARD_M + 5, "NEXT");

  MVPRINTW(BOARD_N / 2, (BOARD_M - INTRO_MESSAGE_LEN) / 2 + 1, INTRO_MESSAGE);
}

void print_rectangle(int top_y, int bottom_y, int left_x, int right_x) {
  MVADDCH(top_y, left_x, ACS_ULCORNER);

  int i = left_x + 1;

  for (; i < right_x; i++) MVADDCH(top_y, i, ACS_HLINE);
  MVADDCH(top_y, i, ACS_URCORNER);

  for (int i = top_y + 1; i < bottom_y; i++) {
    MVADDCH(i, left_x, ACS_VLINE);
    MVADDCH(i, right_x, ACS_VLINE);
  }

  MVADDCH(bottom_y, left_x, ACS_LLCORNER);
  i = left_x + 1;
  for (; i < right_x; i++) MVADDCH(bottom_y, i, ACS_HLINE);
  MVADDCH(bottom_y, i, ACS_LRCORNER);
}

void print_frame(GameInfo_t status) {
  print_stats(status);
  print_fild(status);
}

void print_stats(GameInfo_t status) {
  MVPRINTW(3, BOARD_M + 5, "%d", status.high_score);
  MVPRINTW(7, BOARD_M + 5, "%d", status.score);
  MVPRINTW(11, BOARD_M + 5, "%d", status.level);
  print_next(status);
}

void print_next(GameInfo_t status) {
  for (int i = 0; i < 2; i++)
    for (int j = 0; j < 4; j++) {
      if (status.next[i][j] != 0)
        print_block(9 + i, BOARD_M - 3 + j * 2);
      else
        clear_block(9 + i, BOARD_M - 3 + j * 2);
    }
}

void print_fild(GameInfo_t status) {
  for (int i = 0; i < ROWS_MAP; i++)
    for (int j = 0; j < COLS_MAP; j++)
      if (status.field[i][j])
        print_block(i - MAP_PADDING, (j - 1) * 2);
      else
        clear_block(i - MAP_PADDING, (j - 1) * 2);
}

void print_block(int i, int j) {
  MVADDCH_F(i, j, '[');
  MVADDCH_F(i, j + 1, ']');
}

void clear_block(int i, int j) {
  MVADDCH_F(i, j, ' ');
  MVADDCH_F(i, j + 1, ' ');
}
