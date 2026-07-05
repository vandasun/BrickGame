#ifndef BRICKGAME_H
#define BRICKGAME_H

#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#include <chrono>
#include <thread>

#include "gui/console/BrickGame_frontend.h"

#define WIN_INIT(time)    \
  {                       \
    initscr();            \
    noecho();             \
    curs_set(0);          \
    keypad(stdscr, TRUE); \
    timeout(time);        \
  }

void game_loop();
UserAction_t get_signal(int user_input);

#endif