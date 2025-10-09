#ifndef TYPES_H
#define TYPES_H

#define FIELD_WIDTH 10
#define FIELD_HEIGHT 20
#define MAX_LEN_SNAKE 200

#define WINDOW_HEIGHT 600
#define WINDOW_WIDTH 500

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
  Point() : x(0), y(0) {}
  Point(int x, int y) : x(x), y(y) {}
};
}  // namespace s21

#endif
