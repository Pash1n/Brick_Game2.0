#ifndef TYPES_H
#define TYPES_H

typedef enum {
  Start,
  Pause,
  Terminate,
  Left,
  Right,
  Up,
  Down,
  Action
} UserAction_t;

typedef struct {
  int **field;
  int **next;
  int score;
  int high_score;
  int level;
  int speed;
  int pause;
} GameInfo_t;

struct Point {
  int x;
  int y;
  Point() = default;
  Point(int x, int y) : x(x), y(y) {}
};

enum Direction { UP, DOWN, LEFT, RIGHT };
#endif
