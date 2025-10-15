#include <locale.h>
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#include "../../brick_game/common/types.h"
#include "../../brick_game/snake/controller/controller.h"

extern "C" {
#include "cli.h"
}
// void draw_field(int **field);
// void draw_menu(int **next, int score, int level, double speed, int
// *hard_drop,
//                int highscore);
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

int main() {
  // Инициализация ncurses
  srand(time(NULL));
  setlocale(LC_ALL, "");

  initscr();
  noecho();
  curs_set(0);
  timeout(100);
  keypad(stdscr, TRUE);
  start_color();
  init_colors();

  // Создаем контроллер змейки
  s21::Controller snake_controller;
  snake_controller.userInput(Start, false);

  bool exit = false;

  while (!exit) {
    // Обработка ввода
    int ch = getch();
    UserAction_t action = None;

    switch (ch) {
      case 'w':
      case 'W':
      case KEY_UP:
        action = Up;
        break;
      case 's':
      case 'S':
      case KEY_DOWN:
        action = Down;
        break;
      case 'a':
      case 'A':
      case KEY_LEFT:
        action = Left;
        break;
      case 'd':
      case 'D':
      case KEY_RIGHT:
        action = Right;
        break;
      case 'p':
      case 'P':
        action = Pause;
        break;
      case 'q':
      case 'Q':
        action = Terminate;
        break;
      case 10:
      case ' ':
        action = Start;
        break;  // Enter/Space
    }

    // Отправляем действие в контроллер
    if (action != None) {
      snake_controller.userInput(action, false);
    }

    // Обновляем игру
    snake_controller.updateGame();

    // Получаем состояние
    GameInfo_t state = snake_controller.getGameState();

    // Очищаем экран
    clear();

    // Используем твою отрисовку из cli.c
    draw_field(state.field);
    draw_menu(NULL, state.score, state.level, state.speed, NULL,
              state.high_score, 2);

    // Дополнительная информация для змейки
    // if (state.pause == 1) {
    //   mvprintw(10, 8, "=== PAUSED ===");
    //   mvprintw(11, 6, "Press P to continue");
    // } else if (state.pause == 2) {
    //   mvprintw(10, 6, "=== SNAKE GAME ===");
    //   mvprintw(11, 5, "Press ENTER to start");
    // } else if (state.pause == 3) {
    //   mvprintw(10, 8, "=== EXIT? ===");
    //   mvprintw(11, 6, "Confirm exit?");
    // }

    refresh();

    // Проверка выхода
    if (action == Terminate) {
      exit = true;
    }

    // Небольшая задержка для плавности
    napms(50);
  }

  endwin();
  return 0;
}