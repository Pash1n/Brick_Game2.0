#ifndef TYPES_H
#define TYPES_H

#define FIELD_WIDTH 10
#define FIELD_HEIGHT 20
#define MAX_LEN_SNAKE 200

#define WINDOW_HEIGHT 600
#define WINDOW_WIDTH 500

#define BOARDS_BEGIN 0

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
  int hard_drop;
  int current_color;
} GameAttrs;

struct Point {
  int x;
  int y;
};

typedef enum {
  GAME_TETRIS,
  GAME_SNAKE,
  GAME_NONE
} GameType_t;

#endif
