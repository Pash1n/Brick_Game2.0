#include "tetris_core.h"

GameInfo_t game;
int figures[7][4][4] = {
    {{0, 0, 0, 0}, {0, 0, 1, 0}, {0, 1, 1, 1}, {0, 0, 0, 0}},
    {{0, 0, 0, 0}, {1, 1, 1, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    {{0, 0, 0, 0}, {0, 1, 1, 0}, {0, 0, 1, 1}, {0, 0, 0, 0}},
    {{0, 0, 0, 0}, {0, 0, 1, 1}, {0, 1, 1, 0}, {0, 0, 0, 0}},
    {{0, 0, 0, 0}, {0, 1, 0, 0}, {0, 1, 1, 1}, {0, 0, 0, 0}},
    {{0, 0, 0, 0}, {0, 0, 0, 1}, {0, 1, 1, 1}, {0, 0, 0, 0}},
    {{0, 0, 0, 0}, {0, 1, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}}};
int figure[4][4] = {{0}};
int hor = FIELD_WIDTH / 3;
int ver = 0;

void choose_figure(int current[4][4]) {
  static int first = -1;
  if (first == -1) {
    first = rand() % 7;
  }
  int second = rand() % 7;
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      game.next[i][j] = figures[second][i][j];
    }
  }
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      current[i][j] = figures[first][i][j];
    }
  }
  game.current_color = random_color(current);

  first = second;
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

void fix_figure(int figure[4][4], int x, int y) {
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      if (figure[i][j]) {
        int fy = y + i;
        int fx = x + j;

        if (fy >= 0 && fy < FIELD_HEIGHT && fx >= 0 && fx < FIELD_WIDTH) {
          game.field[fy][fx] = figure[i][j];
        }
      }
    }
  }
}

void next_level() {
  int now_level = game.level;
  game.level = game.score < 5400 ? game.score / 600 + 1 : 10;
  if (game.level != now_level) {
    game.speed -= (game.level - now_level) / 10.0;
  }
}

int is_full_line() {
  int lines = 0;
  int score = 0;
  for (int i = FIELD_HEIGHT - 1; i > 0; --i) {
    int count = 0;
    for (int j = 0; j < FIELD_WIDTH; ++j) {
      if (game.field[i][j]) {
        count++;
      }
    }
    if (count == 10) {
      lines += 1;
      for (int k = 0; k < FIELD_WIDTH; ++k) {
        game.field[i][k] = 9;
      }
      for (int k = i; k > 0; --k) {
        for (int j = 0; j < FIELD_WIDTH; ++j) {
          game.field[k][j] = game.field[k - 1][j];
        }
      }
      for (int j = 0; j < FIELD_WIDTH; ++j) {
        game.field[0][j] = 0;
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

void userInput(UserAction_t action, bool hold) {
  if (hold) {
  }
  switch (action) {
    case Start:
      if (game.pause == 2 || game.pause == 4) {
        init_game();
        choose_figure(figure);
        game.pause = 0;
      }
      if (game.pause == 3 && game.next) {
        game.pause = 0;
      }
      break;
    case Terminate:
      game.pause = 3;
      break;
    case Pause:
      if (game.pause != 2 && game.pause != 3) {
        game.pause = game.pause == 1 ? 0 : 1;
      }
      break;
    case Down:
      if (!game.pause && can_move_down(figure, hor, ver)) {
        if (game.hard_drop) {
          while (can_move_down(figure, hor, ver)) {
            ver++;
          }
        } else {
          ver++;
        }
      }
      if (!can_move_down(figure, hor, ver) && !game.pause) {
        ver--;
        place_figure(figure, &hor, &ver);
      }
      break;
    case Action:
      if (!game.pause) {
        int temp[4][4] = {{0}};
        int new[4][4] = {{0}};
        copy_figure(figure, temp);
        int res = can_rotate(temp, new, hor, ver);
        if (res == 2) {
          if (can_move_right(figure, hor, ver)) {
            hor++;
          }
          break;
        }
        if (res == 3) {
          if (can_move_left(figure, hor, ver)) {
            hor--;
          }
          break;
        }
        if (res) {
          rotate_figure(figure, new);
        }
      }
      break;
    case Left:
      if (game.pause == 3) {
        game.pause = 0;
      } else if (game.pause == 0) {
        if (can_move_left(figure, hor, ver)) {
          hor--;
        }
      }
      break;
    case Right:
      if (game.pause == 3) {
        game.pause = 5;
      } else if (game.pause == 0) {
        if (can_move_right(figure, hor, ver)) {
          hor++;
        }
      }
      break;
    case Up:
      game.hard_drop = !(game.hard_drop);
      break;
    case None:
      break;
  }
}

double get_time() {
  struct timeval t;
  gettimeofday(&t, NULL);
  return t.tv_sec + t.tv_usec * 1e-6;
}

void init_game() {
  int code = 0;
  srand(time(NULL));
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
    game.pause = 2;
    game.high_score = 0;
    game.hard_drop = 1;
  }
  FILE *fp = fopen("teris_highscore.hsc", "r");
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

int can_move_down(int figure[4][4], int x, int y) {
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
            game.field[ny - 1][nx]) {
          res = 0;
        }
      }
    }
  }
  return res;
}

int can_move_left(int figure[4][4], int x, int y) {
  int res = 1;
  for (int i = 0; i < 4 && res; ++i) {
    for (int j = 0; j < 4 && res; ++j) {
      if (figure[i][j]) {
        int nx = x + j - 2;
        int ny = y + i - 1;

        if (ny >= 0 && nx <= FIELD_WIDTH && game.field[ny][nx]) {
          res = 0;
        }
      }
    }
  }

  return res;
}

int can_move_right(int figure[4][4], int x, int y) {
  int res = 1;
  for (int i = 0; i < 4 && res; ++i) {
    for (int j = 0; j < 4 && res; ++j) {
      if (figure[i][j]) {
        int nx = x + j + 1;
        int ny = y + i - 1;
        if (nx >= FIELD_WIDTH || (ny >= 0 && game.field[ny][nx])) {
          res = 0;
        }
      }
    }
  }

  return res;
}

int can_rotate(int old_figure[4][4], int new_figure[4][4], int x, int y) {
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
                   ny < FIELD_HEIGHT && game.field[ny][nx]) {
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

// void game_loop(double *now, double *last_tick) {
//   if (*now - *last_tick >= game.speed) {
//     *last_tick = *now;
//   } else {
//     *last_tick = *now;
//   }
// }

void place_figure(int figure[4][4], int *hor, int *ver) {
  fix_figure(figure, *hor, *ver);
  choose_figure(figure);
  *hor = FIELD_WIDTH / 3;
  *ver = 0;
}

GameInfo_t updateCurrentState(void) {
  static double last_tick = 0;
  double now = get_time();

  if (!game.pause) {
    if (now - last_tick >= game.speed) {
      if (can_move_down(figure, hor, ver)) {
        ver++;
      } else {
        fix_figure(figure, hor, ver - 1);
        choose_figure(figure);
        hor = FIELD_WIDTH / 3;
        ver = 0;
      }
      last_tick = now;
    }
    game.pause = game_over(game.field) ? 4 : 0;
    game.score += is_full_line(&game);
    next_level();
    if (game.pause == 4) {
      if (game.score > game.high_score) {
        FILE *fp = fopen("teris_highscore.hsc", "w");
        if (fp != NULL) {
          fprintf(fp, "%d", game.score);
          fclose(fp);
        }
      }
    }
  }

  return game;
}