#ifndef TYPES_H
#define TYPES_H

namespace s21 {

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
  int **field = nullptr;
  int **next = nullptr;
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
}  // namespace s21

#endif
