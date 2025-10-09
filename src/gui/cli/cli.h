#ifndef CLI_H
#define CLI_H

#include <ncurses.h>

#define FIELD_WIDTH 10
#define FIELD_HEIGHT 20

#define WINDOW_WIDTH 34
#define WINDOW_HEIGHT 20

#define BOARDS_BEGIN 0

void draw_field(int **field);
void draw_menu(int **next, int score, int level, double speed, int *hard_drop,
               int highscore);

#endif