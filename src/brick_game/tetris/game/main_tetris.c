#include "../../../gui/cli/cli.h"
#include "../../common/games.h"
#include "../../common/types.h"
#include "game_logic.h"
#include "tetris_core.h"

int start_tetris() {
  srand(time(NULL));
  setlocale(LC_ALL, "");
  init_ncurses();
  init_colors();
  init_game();

  while (game.pause != 4) {
    int button = get_user_action(getch());
    userInput(button, false);
    if (game.pause != 4) {
      updateCurrentState();
      draw_field(game.field);
      if (!draw_state(&game)) {
        draw_menu(&game, GAME_TETRIS);
        draw_figure(game, figure, hor, ver);
        refresh();
      }
    }
  }

  endwin();
  free(game.field);
  free(game.next);
  return 0;
}