#ifndef TETRIS_CORE_H
#define TETRIS_CORE_H

#include <locale.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <time.h>

#include "../../common/types.h"

extern GameInfo_t game;
extern GameAttrs attrs;
extern int figures[7][4][4];
extern int figure[4][4];
extern int hor;
extern int ver;

void choose_figure(int current[4][4]);
void rotate_figure(int figure[4][4], int new_figure[4][4]);
void copy_figure(int figure_1[4][4], int figure_2[4][4]);
void fix_figure(int figure[4][4], int x, int y);
void next_level();
int is_full_line();
int game_over(int **field);
double get_time();
void init_game();
int random_color(int figure[4][4]);
int can_move_down(int figure[4][4], int x, int y);
int can_move_left(int figure[4][4], int x, int y);
int can_move_right(int figure[4][4], int x, int y);
int can_rotate(int old_figure[4][4], int new_figure[4][4], int x, int y);
void userInput(UserAction_t action, bool hold);
void place_figure(int figure[4][4], int *hor, int *ver);
GameInfo_t updateCurrentState(void);

#endif