#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

#include <stdbool.h>
#include <sys/time.h>

#include "../../../gui/cli/cli.h"
#include "../../common/types.h"

extern GameInfo_t game;
extern GameAttrs attrs;
extern int figures[7][4][4];
extern int figure[4][4];
extern int hor;
extern int ver;
extern double last_tick;

void draw_figure(int figure[4][4], int x, int y, GameAttrs attrs);
void rotate_figure(int figure[4][4], int new_figure[4][4]);
void copy_figure(int figure_1[4][4], int figure_2[4][4]);
void fix_figure(GameInfo_t *game, int figure[4][4], int x, int y);
void init_ncurses();
void init_colors();
UserAction_t get_user_action(int key);
void keyboard_controls(GameInfo_t *game, GameAttrs *attrs, UserAction_t button,
                       int figure[4][4], int *hor, int *ver);
void game_loop(GameInfo_t *game, int figure[4][4], int *ver, int *hor,
               double *now, double *last_tick, GameAttrs *attrs);
void choose_figure(int figures[][4][4], int current[4][4], GameInfo_t *game,
                   GameAttrs *attrs);
void next_level(GameInfo_t *game);
void place_figure(GameInfo_t *game, int figure[4][4], int *hor, int *ver,
                  GameAttrs *attrs);
double get_time();
int game_over(int **field);
int is_full_line(int **field, GameInfo_t *game, GameAttrs *attrs);
GameInfo_t updateCurrentState();
void userInput(UserAction_t action, bool hold);

void init_game();
int random_color(int figure[4][4]);
int can_move_down(GameInfo_t *game, int figure[4][4], int x, int y);
int can_move_left(GameInfo_t *game, int figure[4][4], int x, int y);
int can_move_right(GameInfo_t *game, int figure[4][4], int x, int y);
int can_rotate(GameInfo_t *game, int old_figure[4][4], int new_figure[4][4],
               int x, int y);
int game_over_and_pause(GameInfo_t *game, UserAction_t button, int figure[4][4],
                        int *exit, GameAttrs *attrs);
#endif