#include "../../../gui/cli/cli.h"
#include "../../common/types.h"
#include "game_logic.h"
#include "tetris_core.h"

int main() {
  srand(time(NULL));
  setlocale(LC_ALL, "");
  init_ncurses();
  init_colors();
  init_game();

  int exit = 0;

  while (!exit) {
    int button = get_user_action(getch());
    userInput(button, false);
    updateCurrentState();
    draw_field(game.field);
    if (!game_over_and_pause(&game, button, figure, &exit, &attrs)) {
      draw_menu(game.next, game.score, game.level, game.speed, &attrs.hard_drop,
                game.high_score);
      draw_figure(figure, hor, ver);
      refresh();
    }
  }

  endwin();
  free(game.field);
  free(game.next);
  return 0;
}