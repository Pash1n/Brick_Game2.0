#include <ncurses.h>

// Объявления функций игр
extern int start_tetris();
extern int start_snake();

void show_menu() {
  int choice = 0;
  char *items[] = {"TETRIS", "SNAKE", "EXIT"};
  int exit = 0;
  while (!exit) {
    clear();
    printw("=== BRICK GAME ===\n\n");

    for (int i = 0; i < 3; i++) {
      if (i == choice)
        printw("> ");
      else
        printw("  ");
      printw("%s\n", items[i]);
    }

    refresh();

    int ch = getch();
    if (ch == KEY_UP)
      choice = (choice - 1 + 3) % 3;
    else if (ch == KEY_DOWN)
      choice = (choice + 1) % 3;
    else if (ch == '\n') {
      clear();
      refresh();
      if (choice == 0)
        start_tetris();
      else if (choice == 1)
        start_snake();
      else
        exit = 1;
    }
  }
}

int main() {
  initscr();
  noecho();
  curs_set(0);
  keypad(stdscr, TRUE);
  timeout(100);

  show_menu();

  endwin();
  return 0;
}