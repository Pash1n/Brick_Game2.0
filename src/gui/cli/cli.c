#include "cli.h"

#include <locale.h>
#include <stdlib.h>

void draw_field(GameInfo_t game) {
  attron(COLOR_PAIR(12));
  for (int i = 1; i < FIELD_HEIGHT + 1; ++i) {
    for (int j = 1; j < FIELD_WIDTH * 3 + 5; ++j) {
      if (j > 0 && j < FIELD_WIDTH * 2 + 1) {
        mvprintw(BOARDS_BEGIN + i, BOARDS_BEGIN + j, ".");
      } else {
        mvprintw(BOARDS_BEGIN + i, BOARDS_BEGIN + j, " ");
      }
    }
  }
  for (int i = 1; i < FIELD_HEIGHT + 1; ++i) {
    mvprintw(BOARDS_BEGIN + i, BOARDS_BEGIN, "]");
    mvprintw(BOARDS_BEGIN + i, BOARDS_BEGIN + FIELD_WIDTH * 2 + 1, "[]");
    mvprintw(BOARDS_BEGIN + i, BOARDS_BEGIN + FIELD_WIDTH * 2 + 15, "[]");
  }
  mvprintw(BOARDS_BEGIN, BOARDS_BEGIN, "]><><><><><><><><><><[]><><><><><><[]");
  mvprintw(BOARDS_BEGIN + FIELD_HEIGHT + 1, BOARDS_BEGIN,
           "]><><><><><><><><><><[]><><><><><><[]");
  if (!game.pause) {
    for (int i = 0; i < FIELD_HEIGHT; ++i) {
      for (int j = 0; j < FIELD_WIDTH; ++j) {
        if (game.field[i][j]) {
          if (game.field[i][j] == 9) {
            napms(300);
          }
          attron(COLOR_PAIR(game.field[i][j]));
          mvprintw(BOARDS_BEGIN + i + 1, BOARDS_BEGIN + j * 2 + 1, " ");
          mvprintw(BOARDS_BEGIN + i + 1, BOARDS_BEGIN + j * 2 + 2, " ");
          attroff(COLOR_PAIR(game.field[i][j]));
        }
      }
    }

    attroff(COLOR_PAIR(12));
  }
}

void draw_menu(GameInfo_t* game, int game_type) {
  attron(COLOR_PAIR(12));
  attron(COLOR_PAIR(11));
  mvprintw(4, 27, "NEXT");
  mvprintw(9, 27, "LEVEL");
  mvprintw(10, 27, "%d", game->level);
  mvprintw(16, 27, "SPEED");
  mvprintw(17, 26, "%.1lf", game->speed);
  mvprintw(1, 27, "SCORE");
  mvprintw(2, 29, "%d", game->score);
  mvprintw(19, 25, "HIGHSCORE");
  mvprintw(20, 25, "%d", game->high_score);
  if (game_type == GAME_TETRIS) {
    mvprintw(13, 27, "MODE");
    mvprintw(14, 25, game->hard_drop ? "hard_drop" : "speed_up");
    for (int i = 0; i < 4; ++i) {
      for (int j = 0; j < 4; ++j) {
        if (game->next[i][j]) {
          attron(COLOR_PAIR(1));
          mvaddch(i + 5, j * 2 + 25, ' ');
          mvaddch(i + 5, j * 2 + 26, ' ');
          attroff(COLOR_PAIR(1));
        }
      }
    }
  }
  attroff(COLOR_PAIR(11));
  attroff(COLOR_PAIR(12));
}

int draw_state(GameInfo_t* game) {
  int res = 0;
  if (game->pause == 1) {
    res = 1;
    attron(COLOR_PAIR(11));
    mvprintw(2, 8, "PAUSED");
    mvprintw(4, 1, "Press -p to continue");
    mvprintw(7, 7, "'q'-QUIT");
    attroff(COLOR_PAIR(11));
  }
  if (game->pause == 2) {
    res = 1;
    attron(COLOR_PAIR(11));
    mvprintw(6, 2, "PRESS ENTER BUTTON");
    mvprintw(7, 4, "TO START GAME!");
    mvprintw(10, 7, "'q'-QUIT");
    attroff(COLOR_PAIR(11));
  }

  if (game->pause == 3) {
    res = 1;
    draw_field(*game);
    attron(COLOR_PAIR(11));
    mvprintw(2, 8, "EXIT ?");
    mvprintw(4, 4, "Are you sure??");
    mvprintw(6, 1, "Left(No)  Right(Yes)");
    attroff(COLOR_PAIR(11));
  }

  if (game->pause == 4) {
    res = 1;
    draw_field(*game);
    attron(COLOR_PAIR(11));
    mvprintw(2, 6, "GAME OVER");
    mvprintw(4, 2, "ENTER - Try again");
    mvprintw(10, 7, "'q'-QUIT");
    attroff(COLOR_PAIR(11));
    if (game->high_score < game->score) {
      attron(COLOR_PAIR(10));
      mvprintw(12, 1, " CONGRATULATIONS!!! ");
      mvprintw(13, 1, "  NEW WORLD RECORD  ");
      mvprintw(14, 1, "                    ");
      mvprintw(15, 1, "      **%d**      ", game->score);
      attroff(COLOR_PAIR(10));
    }
  }

  return res;
}

void draw_figure(GameInfo_t game, int figure[4][4], int x, int y) {
  attron(COLOR_PAIR(game.current_color));
  for (int i = 0; i < 4; ++i)
    for (int j = 0; j < 4; ++j)
      if (figure[i][j]) {
        mvaddch(y + i, x * 2 + j * 2 + 1, ' ');
        mvaddch(y + i, x * 2 + j * 2 + 2, ' ');
      }
  attroff(COLOR_PAIR(game.current_color));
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
  init_pair(8, 33, COLOR_GREEN);
  init_pair(9, COLOR_WHITE, COLOR_WHITE);
  init_pair(10, COLOR_YELLOW, COLOR_BLACK);
  init_pair(11, COLOR_WHITE, COLOR_BLACK);
  init_pair(12, 33, COLOR_BLACK);
}

void init_ncurses() {
  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);
  curs_set(0);
}