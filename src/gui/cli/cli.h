#ifndef CLI_H
#define CLI_H

#include <ncurses.h>

#include "../../brick_game/common/types.h"

void draw_field(int **field);
void draw_menu(int **next, int score, int level, double speed, int *hard_drop,
               int highscore, int game_type);

#endif