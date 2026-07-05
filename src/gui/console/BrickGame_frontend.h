#ifndef BRICKGAME_FRONTEND_H
#define BRICKGAME_FRONTEND_H
#include <ncurses.h>

// #include "../../brick_game/tetris/fsm.h"
#include "../../brick_game/common.h"

void print_frame(GameInfo_t status);
void print_overlay();

#define MVPRINTW(y, x, ...) \
  mvprintw(BOARDS_BEGIN + (y), BOARDS_BEGIN + (x), __VA_ARGS__)
#define MVADDCH(y, x, c) mvaddch(BOARDS_BEGIN + (y), BOARDS_BEGIN + (x), c)
#define MVADDCH_F(y, x, c) \
  mvaddch(BOARDS_BEGIN_X + (y), BOARDS_BEGIN_Y + (x), c)
#define BOARDS_BEGIN 2
#define BOARDS_BEGIN_X BOARDS_BEGIN + 6
#define BOARDS_BEGIN_Y BOARDS_BEGIN + 8

#define ROWS_MAP 20
#define COLS_MAP 10

#define BOARD_N (ROWS_MAP + MAP_PADDING * 2)
#define BOARD_M 30
#define HUD_WIDTH 12
#define MAP_PADDING 3

#define INTRO_MESSAGE_LEN 20
#define INTRO_MESSAGE "Press ENTER to Start"

#endif