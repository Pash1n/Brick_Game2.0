#ifndef CLI_H
#define CLI_H

#include <ncurses.h>

#include "../../brick_game/common/types.h"

void draw_field(GameInfo_t game);
void draw_menu(GameInfo_t *game, int game_type);
int draw_state(GameInfo_t *game);
void draw_figure(GameInfo_t game, int figure[4][4], int x, int y);
void init_colors();
void init_ncurses();

#endif