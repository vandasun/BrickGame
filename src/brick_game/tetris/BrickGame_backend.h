#ifndef BRICKGAME_BACKEND_H
#define BRICKGAME_BACKEND_H

#include <ncurses.h>
#include <stdlib.h>
// #include <time.h>

#include "../common.h"
#include "defines.h"
#include "objects.h"
void brickpos_init(ALL_GameInfo_t *status);
void update_figures(ALL_GameInfo_t *status);
void generation_bricks(int **brick);

void turn(ALL_GameInfo_t *status);
void moveright(ALL_GameInfo_t *status);
void moveleft(ALL_GameInfo_t *status);
int movedown(ALL_GameInfo_t *status);
int check_collision(ALL_GameInfo_t *status);

int add_brick_to_map(ALL_GameInfo_t *status);
void deleting_lines(ALL_GameInfo_t *status);

#endif