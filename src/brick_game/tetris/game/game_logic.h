#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

#include <locale.h>
#include <stdlib.h>
#include <sys/time.h>
#include <time.h>

#include "../../../gui/cli/cli.h"
#include "../../common/types.h"

extern double last_tick;

void init_ncurses();
void init_colors();
UserAction_t get_user_action(int key);
#endif