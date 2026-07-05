#ifndef OBJECTS_H
#define OBJECTS_H

#include "../common.h"

typedef struct {
  int **field;
  int **brick;
  int x;
  int y;
  int **next;
  int score;
  int high_score;
  int level;
  int speed;
  int pause;
  int tick;
} ALL_GameInfo_t;

// typedef struct {
//   int **field;
//   int **next;
//   int score;
//   int high_score;
//   int level;
//   int speed;
//   int pause;
// } GameInfo_t;

#endif