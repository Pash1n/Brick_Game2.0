#include "cli.h"

#include <locale.h>
#include <stdlib.h>

void draw_field(int **field) {
  attron(COLOR_PAIR(8));
  for (int i = 1; i < FIELD_HEIGHT; ++i) {
    for (int j = 1; j < (FIELD_WIDTH + 1) * 2 - 1; ++j) {
      mvprintw(BOARDS_BEGIN + i, BOARDS_BEGIN + j, ".");
    }
  }
  for (int i = 1; i < FIELD_HEIGHT; ++i) {
    mvprintw(BOARDS_BEGIN + i, BOARDS_BEGIN, "]");
    mvprintw(BOARDS_BEGIN + i, BOARDS_BEGIN + FIELD_WIDTH * 2 + 1, "[");
  }
  mvprintw(BOARDS_BEGIN, BOARDS_BEGIN, "]>>>>>>>>>><<<<<<<<<<[");
  mvprintw(BOARDS_BEGIN + FIELD_HEIGHT, BOARDS_BEGIN, "]>>>>>>>>>><<<<<<<<<<[");
  for (int i = 0; i < 20; ++i) {
    for (int j = 0; j < 20; ++j) {
      if (field[i][j]) {
        attron(COLOR_PAIR(field[i][j]));
        mvprintw(BOARDS_BEGIN + i + 1, BOARDS_BEGIN + j * 2 + 1, " ");
        mvprintw(BOARDS_BEGIN + i + 1, BOARDS_BEGIN + j * 2 + 2, " ");
        attroff(COLOR_PAIR(field[i][j]));
      }
    }
  }

  attroff(COLOR_PAIR(8));
}

void draw_menu(int **next, int score, int level, double speed, int *hard_drop,
               int highscore) {
  attron(COLOR_PAIR(11));
  mvprintw(1, 37, "NEXT");
  mvprintw(6, 37, "LEVEL");
  mvprintw(7, 37, "%d", level);
  mvprintw(9, 37, "SPEED");
  mvprintw(10, 36, "%.1lf sec.", speed);
  mvprintw(1, 4, "SCORE");
  mvprintw(2, 4, "%d", score);
  mvprintw(7, 2, "'q'-QUIT");
  mvprintw(8, 2, "'P'-PAUSE");
  mvprintw(11, 2, "< - LEFT");
  mvprintw(12, 2, "> - RIGHT");
  mvprintw(13, 2, "v - DOWN");
  mvprintw(15, 3, "space-");
  mvprintw(16, 3, "ROTATE");
  mvprintw(13, 37, "MODE");
  mvprintw(14, 35, *hard_drop ? "hard_drop" : "speed_up");
  mvprintw(19, 35, "HIGHSCORE");
  mvprintw(20, 35, "%d", highscore);
  mvprintw(18, 1, "'s'- change");
  mvprintw(19, 2, "drop mode");
  attroff(COLOR_PAIR(11));
  attron(COLOR_PAIR(1));

  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      if (next[i][j]) {
        mvaddch(i + 2, j * 2 + 35, ' ');
        mvaddch(i + 2, j * 2 + 36, ' ');
      }
    }
  }
  attroff(COLOR_PAIR(1));
}