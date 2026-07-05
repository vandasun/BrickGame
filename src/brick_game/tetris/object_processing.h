#ifndef OBJECT_PROCESSING_H
#define OBJECT_PROCESSING_H

#include "../common.h"
#include "BrickGame_backend.h"
#include "defines.h"
#include "objects.h"
ALL_GameInfo_t *ALL_creat_GameInfo();
ALL_GameInfo_t *state_init();
void state_GameInfo();
GameInfo_t updateCurrentState();

int **init_memory(size_t row, size_t cols);
void free_arr(int **arr, int nam_row);

void update_record(ALL_GameInfo_t *status);

void free_all(ALL_GameInfo_t *status);

#endif
