#include "game_logic.h"

#include "tetris_core.h"

void draw_figure(int figure[4][4], int x, int y) {
  attron(COLOR_PAIR(attrs.current_color));
  for (int i = 0; i < 4; ++i)
    for (int j = 0; j < 4; ++j)
      if (figure[i][j]) {
        mvaddch(y + i, x * 2 + j * 2 + 1, ' ');
        mvaddch(y + i, x * 2 + j * 2 + 2, ' ');
      }
  attroff(COLOR_PAIR(attrs.current_color));
}

void init_colors() {
  start_color();
  use_default_colors();
  init_pair(1, 33, 33);
  init_pair(2, 57, 57);
  init_pair(3, 82, 82);
  init_pair(4, 196, 196);
  init_pair(5, 226, 226);
  init_pair(6, 90, 90);
  init_pair(7, 163, 163);
  init_pair(8, 33, COLOR_BLACK);
  init_pair(9, COLOR_WHITE, COLOR_WHITE);
  init_pair(10, COLOR_YELLOW, COLOR_BLACK);
  init_pair(11, COLOR_WHITE, COLOR_BLACK);
}

UserAction_t get_user_action(int key) {
  switch (key) {
    case KEY_LEFT:
      return Left;
    case KEY_RIGHT:
      return Right;
    case KEY_UP:
      return Up;
    case KEY_DOWN:
      return Down;
    case ' ':
      return Action;
    case 'p':
    case 'P':
      return Pause;
    case 'q':
    case 'Q':
      return Terminate;
    case '\n':
    case '\r':
      return Start;
    case 's':
    default:
      return None;
  }
}

void init_ncurses() {
  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);
  timeout(0);
  curs_set(0);
}

int game_over_and_pause(GameInfo_t *game, UserAction_t button, int figure[4][4],
                        int *exit, GameAttrs *attrs) {
  int res = 0;
  if (game->pause) {
    res = 1;
    attron(COLOR_PAIR(11));
    mvprintw(2, 20, "PAUSED");
    mvprintw(4, 13, "Press -p to continue");
    mvprintw(7, 2, "'q'-QUIT");
    attroff(COLOR_PAIR(11));
  }
  if (attrs->stop) {
    res = 1;
    attron(COLOR_PAIR(11));
    mvprintw(6, 2, "PRESS ENTER BUTTON");
    mvprintw(7, 4, "TO START GAME!");
    mvprintw(10, 7, "'q'-QUIT");
    attroff(COLOR_PAIR(11));
    if (game->high_score < game->score) {
      attron(COLOR_PAIR(10));
      mvprintw(12, 2, " CONGRATULATIONS!!! ");
      mvprintw(13, 2, "  NEW WORLD RECORD  ");
      mvprintw(14, 2, "                    ");
      mvprintw(15, 2, "      **%d**      ", game->score);
      attroff(COLOR_PAIR(10));
      FILE *fp = fopen(".highscores.hsc", "w");
      fprintf(fp, "%d", game->score);
      fclose(fp);
    }

    if (button == Start) {
      init_game();
      choose_figure(figure);
      attrs->stop = 0;
    }
  }

  if (attrs->exit) {
    res = 1;
    draw_field(game->field);
    attron(COLOR_PAIR(11));
    mvprintw(2, 8, "EXIT ?");
    mvprintw(4, 4, "Are you sure??");
    mvprintw(6, 1, "Left(No)  Right(Yes)");
    attroff(COLOR_PAIR(11));

    if (button == Right) {
      *exit = 1;
    }
    if (button == Left) {
      attrs->exit = 0;
    }
  }

  return res;
}
