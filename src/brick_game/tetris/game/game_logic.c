#include "game_logic.h"

// GameInfo_t updateCurrentState(UserAction_t, bool hold) { return game; }

GameInfo_t game;
GameAttrs attrs;
int figures[7][4][4] = {
    {{0, 0, 0, 0}, {0, 0, 1, 0}, {0, 1, 1, 1}, {0, 0, 0, 0}},
    {{0, 0, 0, 0}, {0, 0, 0, 0}, {2, 2, 2, 2}, {0, 0, 0, 0}},
    {{0, 0, 0, 0}, {0, 3, 3, 0}, {0, 0, 3, 3}, {0, 0, 0, 0}},
    {{0, 0, 0, 0}, {0, 0, 4, 4}, {0, 4, 4, 0}, {0, 0, 0, 0}},
    {{0, 0, 0, 0}, {0, 5, 0, 0}, {0, 5, 5, 5}, {0, 0, 0, 0}},
    {{0, 0, 0, 0}, {0, 0, 0, 6}, {0, 6, 6, 6}, {0, 0, 0, 0}},
    {{0, 0, 0, 0}, {0, 7, 7, 0}, {0, 7, 7, 0}, {0, 0, 0, 0}}};
int figure[4][4] = {{0}};
int hor = FIELD_WIDTH / 3;
int ver = 0;

void choose_figure(int figures[][4][4], int current[4][4], GameInfo_t *game,
                   GameAttrs *attrs) {
  static int first = -1;
  if (first == -1) {
    first = rand() % 7;
  }
  int second = rand() % 7;
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      game->next[i][j] = figures[second][i][j];
    }
  }
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      current[i][j] = figures[first][i][j];
    }
  }
  attrs->current_color = random_color(current);

  first = second;
}

void draw_figure(int figure[4][4], int x, int y, GameAttrs attrs) {
  attron(COLOR_PAIR(attrs.current_color));
  for (int i = 0; i < 4; ++i)
    for (int j = 0; j < 4; ++j)
      if (figure[i][j]) {
        mvaddch(y + i, x * 2 + j * 2 + 1, ' ');
        mvaddch(y + i, x * 2 + j * 2 + 2, ' ');
      }
  attroff(COLOR_PAIR(attrs.current_color));
}

void rotate_figure(int figure[4][4], int new_figure[4][4]) {
  for (int i = 0; i < 4; ++i)
    for (int j = 0; j < 4; ++j) new_figure[i][j] = 0;

  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      if (figure[i][j]) {
        new_figure[j][3 - i] = figure[i][j];
      }
    }
  }
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      figure[i][j] = new_figure[i][j];
    }
  }
}

void copy_figure(int figure_1[4][4], int figure_2[4][4]) {
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      figure_2[i][j] = figure_1[i][j];
    }
  }
}

void fix_figure(GameInfo_t *game, int figure[4][4], int x, int y) {
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      if (figure[i][j]) {
        int fy = y + i;
        int fx = x + j;

        if (fy >= 0 && fy < FIELD_HEIGHT && fx >= 0 && fx < FIELD_WIDTH) {
          game->field[fy][fx] = figure[i][j];
        }
      }
    }
  }
}

void next_level(GameInfo_t *game) {
  int now_level = game->level;
  game->level = game->score < 5400 ? game->score / 600 + 1 : 10;
  if (game->level != now_level) {
    game->speed -= (game->level - now_level) / 10.0;
  }
}

int is_full_line(int **field, GameInfo_t *game, GameAttrs *attrs) {
  int lines = 0;
  int score = 0;
  for (int i = FIELD_HEIGHT - 1; i > 0; --i) {
    int count = 0;
    for (int j = 0; j < FIELD_WIDTH; ++j) {
      if (field[i][j]) {
        count++;
      }
    }
    if (count == 10) {
      lines += 1;
      for (int k = 0; k < FIELD_WIDTH; ++k) {
        field[i][k] = 9;
      }
      draw_field(field);
      draw_menu(game->next, game->score, game->level, game->speed,
                &(attrs->hard_drop), game->high_score);
      refresh();
      napms(100);

      for (int k = i; k > 0; --k) {
        for (int j = 0; j < FIELD_WIDTH; ++j) {
          field[k][j] = field[k - 1][j];
        }
      }

      for (int j = 0; j < FIELD_WIDTH; ++j) {
        field[0][j] = 0;
      }

      i++;
    }
  }
  switch (lines) {
    case 1:
      score = 100;
      break;
    case 2:
      score = 300;
      break;
    case 3:
      score = 700;
      break;
    case 4:
      score = 1500;
      break;
    default:
      score = 0;
      break;
  }
  return score;
}

int game_over(int **field) {
  int res = 0;
  for (int i = 6; i < 16 && !res; ++i) {
    if (field[1][i]) {
      res = 1;
    }
  }
  return res;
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

void keyboard_controls(GameInfo_t *game, GameAttrs *attrs, int button,
                       int figure[4][4], int *hor, int *ver) {
  switch (button) {
    case Terminate:
      attrs->exit = 1;
      break;
    case Pause:
      if (!attrs->stop && !attrs->exit) {
        game->pause = !game->pause;
      }
      break;
    case Down:
      if (!game->pause && !attrs->stop && !attrs->exit &&
          can_move_down(game, figure, *hor, *ver)) {
        if (attrs->hard_drop) {
          while (can_move_down(game, figure, *hor, *ver)) {
            (*ver)++;
          }
        } else {
          (*ver)++;
        }
      }
      if (!can_move_down(game, figure, *hor, *ver) && !attrs->stop) {
        (*ver)--;
        place_figure(game, figure, hor, ver, attrs);
      }
      break;
    case Action:
      if (!game->pause && !attrs->stop) {
        int temp[4][4] = {{0}};
        int new[4][4] = {{0}};
        copy_figure(figure, temp);
        int res = can_rotate(game, temp, new, *hor, *ver);
        if (res == 2) {
          if (can_move_right(game, figure, *hor, *ver)) {
            (*hor)++;
          }
          break;
        }
        if (res == 3) {
          if (can_move_left(game, figure, *hor, *ver)) {
            (*hor)--;
          }
          break;
        }
        if (res) {
          rotate_figure(figure, new);
        }
      }
      break;
    case Left:
      if (!game->pause && !attrs->stop) {
        if (can_move_left(game, figure, *hor, *ver)) {
          (*hor)--;
        }
      }
      break;
    case Right:
      if (!game->pause && !attrs->stop) {
        if (can_move_right(game, figure, *hor, *ver)) {
          (*hor)++;
        }
      }
      break;
    case Up:
      attrs->hard_drop = !(attrs->hard_drop);
      break;
  }
}

void place_figure(GameInfo_t *game, int figure[4][4], int *hor, int *ver,
                  GameAttrs *attrs) {
  fix_figure(game, figure, *hor, *ver);
  choose_figure(figures, figure, game, attrs);
  *hor = FIELD_WIDTH / 3;
  *ver = 0;
}

void game_loop(GameInfo_t *game, int figure[4][4], int *ver, int *hor,
               double *now, double *last_tick, GameAttrs *attrs) {
  if (*now - *last_tick >= game->speed) {
    if (can_move_down(game, figure, *hor, *ver)) {
      (*ver)++;
      *last_tick = *now;

    } else {
      fix_figure(game, figure, *hor, *ver - 1);
      choose_figure(figures, figure, game, attrs);
      *hor = FIELD_WIDTH / 3;
      *ver = 0;
      *last_tick = *now;
    }
  }
}

double get_time() {
  struct timeval t;
  gettimeofday(&t, NULL);
  return t.tv_sec + t.tv_usec * 1e-6;
}

void init_game() {
  int code = 0;
  game.field = calloc(FIELD_HEIGHT + 1, sizeof(int *));
  if (!game.field) {
    code = 1;
  }
  for (int i = 0; i < 21 && !code; ++i) {
    game.field[i] = calloc(FIELD_HEIGHT, sizeof(int));
    if (!game.field[i]) {
      code = 1;
      for (int j = 0; j < i; ++j) {
        free(game.field[j]);
      }
      free(game.field);
    }
  }

  if (!code) {
    game.next = calloc(4, sizeof(int *));
    if (!game.next) {
      code = 1;
    }

    for (int i = 0; i < 4 && !code; ++i) {
      game.next[i] = calloc(4, sizeof(int));
      if (!game.next[i]) {
        code = 1;
        for (int j = 0; j < i; ++j) {
          free(game.next[j]);
        }
        free(game.next);
      }
    }
  }
  if (!code) {
    game.score = 0;
    game.level = 1;
    game.speed = 1.0;
    game.pause = 0;
    attrs.stop = 1;
    attrs.exit = 0;
    game.high_score = 0;
    attrs.hard_drop = 1;
  }
  FILE *fp = fopen(".highscores.hsc", "r");
  if (fp != NULL) {
    if (fscanf(fp, "%d", &game.high_score) != 1) {
      game.high_score = 0;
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
        int nx = x + j - 2;
        int ny = y + i - 1;

        if (ny >= 0 && nx <= FIELD_WIDTH && game->field[ny][nx]) {
          res = 0;
        }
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
        if (nx >= FIELD_WIDTH || (ny >= 0 && game->field[ny][nx])) {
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
        } else if (nx < 0) {
          res = 2;
        } else if (nx >= FIELD_WIDTH) {
          res = 3;
        }
      }
    }
  }

  return res;
}

int game_over_and_pause(GameInfo_t *game, int button, int figure[4][4],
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
      int writed = 0;
      attron(COLOR_PAIR(10));
      mvprintw(12, 2, " CONGRATULATIONS!!! ");
      mvprintw(13, 2, "  NEW WORLD RECORD  ");
      mvprintw(14, 2, "                    ");
      mvprintw(15, 2, "      **%d**      ", game->score);
      attroff(COLOR_PAIR(10));
      if (!writed) {
        FILE *fp = fopen(".highscores.hsc", "w");
        fprintf(fp, "%d", game->score);
        fclose(fp);
      }
    }

    if (button == Start) {
      init_game();
      choose_figure(figures, figure, game, attrs);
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

void userInput(UserAction_t action, bool hold) {
  if (!hold) {
  }
  switch ((int)action) {
    case Down:
      if (!game.pause && !attrs.stop && !attrs.exit &&
          can_move_down(&game, figure, hor, ver)) {
        if (attrs.hard_drop) {
          while (can_move_down(&game, figure, hor, ver)) {
            ver++;
          }
          // После hard drop сразу фиксируем
          fix_figure(&game, figure, hor, ver);
          choose_figure(figures, figure, &game, &attrs);
          hor = FIELD_WIDTH / 3;
          ver = 0;
        } else {
          ver++;
          // После обычного движения вниз проверяем
          if (!can_move_down(&game, figure, hor, ver)) {
            fix_figure(&game, figure, hor, ver);
            choose_figure(figures, figure, &game, &attrs);
            hor = FIELD_WIDTH / 3;
            ver = 0;
          }
        }
      }
      break;
      // остальные case без изменений
  }
}

GameInfo_t updateCurrentState(void) {
  static double last_tick = 0;
  double now = get_time();

  if (!game.pause && !attrs.stop && !attrs.exit) {
    // Автоматическое движение по таймеру
    if (now - last_tick >= game.speed) {
      if (can_move_down(&game, figure, hor, ver)) {
        ver++;
      } else {
        // Фиксируем если не можем двигаться вниз
        fix_figure(&game, figure, hor, ver);
        choose_figure(figures, figure, &game, &attrs);
        hor = FIELD_WIDTH / 3;
        ver = 0;

        // Проверяем линии после фиксации
        game.score += is_full_line(game.field, &game, &attrs);
        attrs.stop = game_over(game.field);
      }
      last_tick = now;
    }

    // Обновляем уровень
    next_level(&game);

    // Обновляем рекорд
    if (game.score > game.high_score) {
      game.high_score = game.score;
    }
  }

  return game;
}