#include <check.h>
#include <stdlib.h>

#include "../../../gui/cli/cli.h"
#include "../functions.h"
#include "../game_logic.h"

GameInfo_t game;

START_TEST(game_init) {
  init_game(&game);
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 20; j++) {
      ck_assert_int_eq(game.field[i][j], 0);
    }
  }
}

END_TEST

START_TEST(move_down) {
  init_game(&game);
  game.field[1][6] = 1;
  int figure[4][4] = {{0}};
  choose_figure(figures, figure, &game);
  ck_assert_int_eq(can_move_down(&game, figure, 1, 1), 1);
}
END_TEST

START_TEST(move_right) {
  init_game(&game);
  game.field[1][6] = 1;
  int figure[4][4] = {{0}};
  choose_figure(figures, figure, &game);
  ck_assert_int_eq(can_move_right(&game, figure, 1, 1), 1);
}
END_TEST

START_TEST(move_left) {
  init_game(&game);
  game.field[1][6] = 1;
  int figure[4][4] = {{0}};
  choose_figure(figures, figure, &game);
  ck_assert_int_eq(can_move_left(&game, figure, 1, 1), 0);
}
END_TEST

START_TEST(rotation) {
  init_game(&game);
  int figure[4][4] = {{0, 0, 0, 0}, {0, 0, 1, 0}, {0, 1, 1, 1}, {0, 0, 0, 0}};
  int new_figure[4][4];
  int expected_figure[4][4] = {
      {0, 0, 0, 0}, {0, 1, 0, 0}, {0, 1, 1, 0}, {0, 1, 0, 0}};

  rotate_figure(figure, new_figure);
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      ck_assert_int_eq(new_figure[i][j] == expected_figure[i][j], 1);
    }
  }
}
END_TEST

START_TEST(can_rotation) {
  init_game(&game);
  game.field[1][6] = 1;
  int figure[4][4] = {{0, 0, 0, 0}, {0, 0, 1, 0}, {0, 1, 1, 1}, {0, 0, 0, 0}};
  int new_figure[4][4];

  ck_assert_int_eq(can_rotate(&game, figure, new_figure, 5, 5), 1);
}
END_TEST

START_TEST(game_over_pause) {
  init_game(&game);
  game.score = 100;
  game.high_score = 0;
  int exit = 0;
  int button = 'p';
  int figure[4][4];
  choose_figure(figures, figure, &game);
  ck_assert_int_eq(game_over_and_pause(&game, button, figure, &exit), 1);
  game.pause = 1;
  game.stop = 0;
  ck_assert_int_eq(game_over_and_pause(&game, button, figure, &exit), 1);
  game.stop = 1;
  button = Start;
  ck_assert_int_eq(game_over_and_pause(&game, button, figure, &exit), 1);
}
END_TEST

START_TEST(fix_fig) {
  init_game(&game);
  int figure[4][4];
  choose_figure(figures, figure, &game);
  fix_figure(&game, figure, 19, 3);
  int no_clear = 0;
  for (int i = 0; i < 20 && !no_clear; ++i) {
    for (int j = 0; j < 20; ++j) {
      if (game.field[i][j]) {
        no_clear = 1;
      }
    }
  }
  ck_assert_int_eq(no_clear, 1);
}
END_TEST

START_TEST(level) {
  init_game(&game);
  game.score = 600;
  next_level(&game);
  ck_assert_int_eq(game.level, 2);
  ck_assert_double_eq(game.speed, 0.9);
}
END_TEST

START_TEST(full) {
  init_game(&game);
  for (int i = 0; i < 20; i++) {
    game.field[18][i] = 1;
  }
  ck_assert_int_eq(is_full_line(game.field, &game), 100);
  for (int i = 3; i < 5; i++) {
    for (int j = 0; j < 20; j++) {
      game.field[i][j] = 1;
    }
  }
  ck_assert_int_eq(is_full_line(game.field, &game), 300);
  for (int i = 3; i < 6; i++) {
    for (int j = 0; j < 20; j++) {
      game.field[i][j] = 1;
    }
  }
  ck_assert_int_eq(is_full_line(game.field, &game), 700);
  for (int i = 3; i < 7; i++) {
    for (int j = 0; j < 20; j++) {
      game.field[i][j] = 1;
    }
  }
  ck_assert_int_eq(is_full_line(game.field, &game), 1500);
}
END_TEST

START_TEST(copy) {
  init_game(&game);
  int figure[4][4];
  int res = 0;
  choose_figure(figures, figure, &game);
  int new_figure[4][4];
  copy_figure(figure, new_figure);
  for (int i = 0; i < 4 && !res; ++i) {
    for (int j = 0; j < 4; ++j) {
      res = (figure[i][j] != new_figure[i][j]);
    }
  }
  ck_assert_int_eq(res, 0);
}
END_TEST

START_TEST(get_action) {
  init_game(&game);
  ck_assert_int_eq(get_user_action(KEY_UP), Up);
  ck_assert_int_eq(get_user_action(KEY_DOWN), Down);
  ck_assert_int_eq(get_user_action(KEY_LEFT), Left);
  ck_assert_int_eq(get_user_action(KEY_RIGHT), Right);
  ck_assert_int_eq(get_user_action('q'), Terminate);
  ck_assert_int_eq(get_user_action('p'), Pause);
  ck_assert_int_eq(get_user_action(' '), Action);
  ck_assert_int_eq(get_user_action('\n'), Start);
  ck_assert_int_eq(get_user_action('y'), Yes);
  ck_assert_int_eq(get_user_action('n'), No);
  ck_assert_int_eq(get_user_action('s'), Switch);
  ck_assert_int_eq(get_user_action('w'), Up);
}
END_TEST

START_TEST(controls) {
  init_game(&game);
  game.stop = 0;
  int exit = 0;
  int hor = 8, ver = 3;
  int mode = 0;
  int figure[4][4];
  double last_tick = get_time();
  double now = last_tick + 1;
  choose_figure(figures, figure, &game);
  int new_figure[4][4];
  copy_figure(figure, new_figure);
  int button = Down;
  keyboard_controls(&game, button, figure, &hor, &ver);
  ck_assert_int_eq(ver, 0);
  button = Left;
  keyboard_controls(&game, button, figure, &hor, &ver);
  ck_assert_int_eq(hor, 8);
  button = Right;
  keyboard_controls(&game, button, figure, &hor, &ver);
  ck_assert_int_eq(hor, 9);
  button = Terminate;
  keyboard_controls(&game, button, figure, &hor, &ver);
  ck_assert_int_eq(game.exit, 1);
  button = No;
  game_over_and_pause(&game, button, figure, &exit);
  keyboard_controls(&game, button, figure, &hor, &ver);
  ck_assert_int_eq(game.exit, 0);
  button = Pause;
  keyboard_controls(&game, button, figure, &hor, &ver);
  ck_assert_int_eq(game.pause, 1);
  game_loop(&game, figure, &ver, &hor, &now, &last_tick);
  button = Switch;
  keyboard_controls(&game, button, figure, &hor, &ver);
  ck_assert_int_eq(mode, 0);
  button = Action;
  game.pause = 0;
  keyboard_controls(&game, button, figure, &hor, &ver);
  int res = 1;
  for (int i = 0; i < 4 && res; ++i) {
    for (int j = 0; j < 4 && res; ++j) {
      res = figure[i][j] == new_figure[i][j];
    }
  }
  mode = 1;
  ver = 0;
  keyboard_controls(&game, button, figure, &hor, &ver);
  button = Down;
  keyboard_controls(&game, button, figure, &hor, &ver);
  ck_assert_int_eq(ver, 1);
}
END_TEST

START_TEST(place) {
  init_game(&game);
  int res = 0;
  game.stop = 0;
  int hor = 9, ver = 1;
  int figure[4][4];
  choose_figure(figures, figure, &game);
  while (can_move_down(&game, figure, hor, ver)) {
    ver++;
  }

  place_figure(&game, figure, &hor, &ver);
  for (int i = 0; i < 20 && !res; ++i) {
    res = 1;
  }
  ck_assert_int_eq(res, 1);
}
END_TEST

START_TEST(loop) {
  init_game(&game);
  int res = 0;
  game.stop = 0;
  int hor = 9, ver = 1;
  int figure[4][4];
  choose_figure(figures, figure, &game);
  while (can_move_down(&game, figure, hor, ver)) {
    ver++;
  }

  place_figure(&game, figure, &hor, &ver);
  for (int i = 0; i < 20 && !res; ++i) {
    res = 1;
  }
  ck_assert_int_eq(res, 1);
}
END_TEST

START_TEST(over) {
  init_game(&game);
  game.stop = 0;
  game.field[1][9] = 1;
  ck_assert_int_eq(game_over(game.field), 1);
}
END_TEST

Suite *all_tests_suite(void) {
  Suite *s;
  TCase *tc_core;

  s = suite_create("All Tests");

  tc_core = tcase_create("Core");

  tcase_add_test(tc_core, game_init);
  tcase_add_test(tc_core, move_down);
  tcase_add_test(tc_core, move_right);
  tcase_add_test(tc_core, move_left);
  tcase_add_test(tc_core, rotation);
  tcase_add_test(tc_core, can_rotation);
  tcase_add_test(tc_core, game_over_pause);
  tcase_add_test(tc_core, level);
  tcase_add_test(tc_core, fix_fig);
  tcase_add_test(tc_core, full);
  tcase_add_test(tc_core, copy);
  tcase_add_test(tc_core, get_action);
  tcase_add_test(tc_core, controls);
  tcase_add_test(tc_core, place);
  tcase_add_test(tc_core, loop);
  tcase_add_test(tc_core, over);

  suite_add_tcase(s, tc_core);

  return s;
}

int main(void) {
  int number_failed;
  Suite *s;
  SRunner *sr;

  s = all_tests_suite();
  sr = srunner_create(s);

  srunner_run_all(sr, CK_NORMAL);
  number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);

  return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}