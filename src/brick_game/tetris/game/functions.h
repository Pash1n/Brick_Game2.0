#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include "../../../gui/cli/cli.h"
#include "../common/types.h"
#include "game_logic.h"

void init_game(GameInfo_t *game, GameAttrs *attrs);
int random_color(int figure[4][4]);
int can_move_down(GameInfo_t *game, int figure[4][4], int x, int y);
int can_move_left(GameInfo_t *game, int figure[4][4], int x, int y);
int can_move_right(GameInfo_t *game, int figure[4][4], int x, int y);
int can_rotate(GameInfo_t *game, int old_figure[4][4], int new_figure[4][4],
               int x, int y);
int game_over_and_pause(GameInfo_t *game, int button, int figure[4][4],
                        int *exit, GameAttrs *attrs);

#endif