#include "../../../gui/cli/cli.h"
#include "../common/types.h"
#include "functions.h"
#include "game_logic.h"

int main() {
  srand(time(NULL));
  setlocale(LC_ALL, "");
  init_ncurses();
  init_colors();
  GameInfo_t game;
  GameAttrs attrs;
  init_game(&game, &attrs);

  int exit = 0;
  int figure[4][4] = {{0}};
  int ver = 0;
  int hor = FIELD_WIDTH / 3;
  double last_tick = get_time();
  int button = 0;
  while (!exit) {
    button = get_user_action(getch());
    double now = get_time();
    keyboard_controls(&game, &attrs, button, figure, &hor, &ver);
    draw_field(game.field);
    if (!game_over_and_pause(&game, button, figure, &exit, &attrs)) {
      attrs.stop = game_over(game.field);
      game.score += is_full_line(game.field, &game, &attrs);
      game_loop(&game, figure, &ver, &hor, &now, &last_tick, &attrs);
      draw_menu(game.next, game.score, game.level, game.speed, &attrs.hard_drop,
                game.high_score);
      draw_figure(figure, hor, ver, attrs);
      next_level(&game);
      refresh();
    }
  }
  endwin();
  free(game.field);
  free(game.next);
  return 0;
}
