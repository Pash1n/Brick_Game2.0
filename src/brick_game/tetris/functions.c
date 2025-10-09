#include "functions.h"

#include "../../gui/cli/cli.h"
#include "game_logic.h"
#include "tetris.h"

void init_game(GameInfo_t *game, helps *attrs) {
  int code = 0;
  game->field = calloc(FIELD_HEIGHT + 1, sizeof(int *));
  if (!game->field) {
    code = 1;
  }
  for (int i = 0; i < 21 && !code; ++i) {
    game->field[i] = calloc(FIELD_HEIGHT, sizeof(int));
    if (!game->field[i]) {
      code = 1;
      for (int j = 0; j < i; ++j) {
        free(game->field[j]);
      }
      free(game->field);
    }
  }

  if (!code) {
    game->next = calloc(4, sizeof(int *));
    if (!game->next) {
      code = 1;
    }

    for (int i = 0; i < 4 && !code; ++i) {
      game->next[i] = calloc(4, sizeof(int));
      if (!game->next[i]) {
        code = 1;
        for (int j = 0; j < i; ++j) {
          free(game->next[j]);
        }
        free(game->next);
      }
    }
  }
  if (!code) {
    game->score = 0;
    game->level = 1;
    game->speed = 1.0;
    game->pause = 0;
    attrs->stop = 1;
    attrs->exit = 0;
    game->high_score = 0;
    attrs->hard_drop = 1;
  }
  FILE *fp = fopen(".highscores.hsc", "r");
  if (fp != NULL) {
    if (fscanf(fp, "%d", &game->high_score) != 1) {
      game->high_score = 0;
      fclose(fp);
    }
  }
}

int random_color(int figure[4][4]) {
  int rand_color = rand() % 6 + 1;
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      if (figure[i][j]) {
        figure[i][j] = rand_color;
      }
    }
  }
  return rand_color;
}

int can_move_down(GameInfo_t *game, int figure[4][4], int x, int y) {
  int res = 1;
  for (int i = 3; i >= 0 && res; --i) {
    for (int j = 0; j < 4 && res; ++j) {
      if (figure[i][j]) {
        int ny = y + i + 1;
        int nx = x + j;

        if (ny >= FIELD_HEIGHT + 1) {
          res = 0;
        }

        if (ny >= 0 && ny <= FIELD_HEIGHT && nx >= 0 && nx < FIELD_WIDTH &&
            game->field[ny - 1][nx]) {
          res = 0;
        }
      }
    }
  }
  return res;
}

int can_move_left(GameInfo_t *game, int figure[4][4], int x, int y) {
  int res = 1;
  for (int i = 0; i < 4 && res; ++i) {
    for (int j = 0; j < 4 && res; ++j) {
      if (figure[i][j]) {
        int nx = x + j - 1;
        int ny = y + i - 1;

        if (nx < 6 || (ny >= 0 && nx < FIELD_WIDTH && game->field[ny][nx]))
          res = 0;
      }
    }
  }

  return res;
}

int can_move_right(GameInfo_t *game, int figure[4][4], int x, int y) {
  int res = 1;
  for (int i = 0; i < 4 && res; ++i) {
    for (int j = 0; j < 4 && res; ++j) {
      if (figure[i][j]) {
        int nx = x + j + 1;
        int ny = y + i - 1;
        if (nx >= FIELD_WIDTH - 28 || (ny >= 0 && game->field[ny][nx])) {
          res = 0;
        }
      }
    }
  }

  return res;
}

int can_rotate(GameInfo_t *game, int old_figure[4][4], int new_figure[4][4],
               int x, int y) {
  int res = 1;
  rotate_figure(old_figure, new_figure);

  for (int i = 0; i < 4 && res; ++i) {
    for (int j = 0; j < 4 && res; ++j) {
      if (new_figure[i][j]) {
        int nx = x + j;
        int ny = y + i;
        if (ny < 1 || ny > FIELD_HEIGHT) {
          res = 0;
        } else if (ny >= 0 && nx >= 0 && nx < FIELD_WIDTH &&
                   ny < FIELD_HEIGHT && game->field[ny][nx]) {
          res = 0;
        } else if (nx < 6) {
          res = 2;
        } else if (nx >= FIELD_WIDTH - 28) {
          res = 3;
        }
      }
    }
  }

  return res;
}

int game_over_and_pause(GameInfo_t *game, int button, int figure[4][4],
                        int *exit, helps *attrs) {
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
    mvprintw(6, 14, "PRESS ENTER BUTTON");
    mvprintw(7, 16, "TO START GAME!");
    mvprintw(7, 2, "'q'-QUIT");
    attroff(COLOR_PAIR(11));
    if (game->high_score < game->score) {
      int writed = 0;
      attron(COLOR_PAIR(10));
      mvprintw(12, 13, " CONGRATULATIONS!!! ");
      mvprintw(13, 13, "  NEW WORLD RECORD  ");
      mvprintw(14, 13, "                    ");
      mvprintw(15, 13, "      **%d**      ", game->score);
      attroff(COLOR_PAIR(10));
      if (!writed) {
        FILE *fp = fopen(".highscores.hsc", "w");
        fprintf(fp, "%d", game->score);
        fclose(fp);
      }
    }

    if (button == Start) {
      init_game(game, attrs);
      choose_figure(figures, figure, game, attrs);
      attrs->stop = 0;
    }
  }

  if (attrs->exit) {
    res = 1;
    draw_field(game->field);
    attron(COLOR_PAIR(11));
    mvprintw(2, 20, "EXIT ?");
    mvprintw(4, 16, "Are you sure??");
    mvprintw(6, 13, "Left(No)  Right(Yes)");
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
