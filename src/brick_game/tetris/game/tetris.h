#ifndef TETRIS_H
#define TETRIS_H

#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

typedef enum {
  Start,
  Pause,
  Terminate,
  Left,
  Right,
  Up,
  Down,
  Action,
  None
} UserAction_t;

typedef struct {
  int **field;
  int **next;
  int score;
  int high_score;
  int level;
  double speed;
  int pause;
} GameInfo_t;

typedef struct {
  int stop;
  int exit;
  int hard_drop;
  int current_color;
} GameAttrs;

#endif