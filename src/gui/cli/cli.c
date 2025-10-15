#include "cli.h"

#include <locale.h>
#include <stdlib.h>

void draw_field(int **field) {
  attron(COLOR_PAIR(8));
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
  for (int i = 0; i < FIELD_HEIGHT; ++i) {
    for (int j = 0; j < FIELD_WIDTH; ++j) {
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
  attron(COLOR_PAIR(8));
  // mvprintw(BOARDS_BEGIN, (FIELD_WIDTH * 2) + 2, "]>>>>>><<<<<<[");
  // mvprintw(BOARDS_BEGIN + FIELD_HEIGHT + 1, (FIELD_WIDTH * 2) + 2,
  //          "]>>>>>><<<<<<[");
  attron(COLOR_PAIR(11));
  mvprintw(4, 27, "NEXT");
  mvprintw(9, 27, "LEVEL");
  mvprintw(10, 27, "%d", level);
  mvprintw(16, 27, "SPEED");
  mvprintw(17, 26, "%.1lf sec.", speed);
  mvprintw(1, 27, "SCORE");
  mvprintw(2, 29, "%d", score);
  mvprintw(13, 27, "MODE");
  // mvprintw(14, 25, *hard_drop ? "hard_drop" : "speed_up");
  // mvprintw(19, 25, "HIGHSCORE");
  mvprintw(20, 25, "%d", highscore);
  // mvprintw(18, 1, "'s'- change");
  // mvprintw(19, 2, "drop mode");
  attroff(COLOR_PAIR(11));
  attron(COLOR_PAIR(1));

  // for (int i = 0; i < 4; ++i) {
  //   for (int j = 0; j < 4; ++j) {
  //     if (next[i][j]) {
  //       mvaddch(i + 5, j * 2 + 25, ' ');
  //       mvaddch(i + 5, j * 2 + 26, ' ');
  //     }
  //   }
  // }
  attroff(COLOR_PAIR(1));
}