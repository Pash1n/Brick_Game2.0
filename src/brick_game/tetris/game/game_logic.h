#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

#include <sys/time.h>

#include "tetris.h"

extern int figures[7][4][4];
void draw_figure(int figure[4][4], int x, int y, helps attrs);
void rotate_figure(int figure[4][4], int new_figure[4][4]);
void copy_figure(int figure_1[4][4], int figure_2[4][4]);
void fix_figure(GameInfo_t *game, int figure[4][4], int x, int y);
void init_ncurses();
void init_colors();
UserAction_t get_user_action(int key);
void keyboard_controls(GameInfo_t *game, helps *attrs, int button,
                       int figure[4][4], int *hor, int *ver);
void game_loop(GameInfo_t *game, int figure[4][4], int *ver, int *hor,
               double *now, double *last_tick, helps *attrs);
void choose_figure(int figures[][4][4], int current[4][4], GameInfo_t *game,
                   helps *attrs);
void next_level(GameInfo_t *game);
void place_figure(GameInfo_t *game, int figure[4][4], int *hor, int *ver,
                  helps *attrs);
double get_time();
int game_over(int **field);
int is_full_line(int **field, GameInfo_t *game, helps *attrs);

#endif