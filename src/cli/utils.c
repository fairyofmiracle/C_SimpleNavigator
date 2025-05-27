#include "cli.h"

/**
 * Вывести сообщение и принять значение с клавиатуры.
 * @param prompt строка сообщения.
 * @return Код введенного символа.
 */
int key_prompt(const char *prompt) {
  attron(A_BOLD);
  addstr(prompt);
  attroff(A_BOLD);
  return getch();
}

/**
 * @brief Вывести сообщение об ошибке.
 * @param message строка сообщения.
 */
void show_error(const char *message) {
  attron(COLOR_PAIR(3) | A_BOLD);
  mvprintw(LINES / 2, (COLS - strlen(message)) / 2, "%s", message);
  attroff(COLOR_PAIR(3) | A_BOLD);
  mvprintw(LINES / 2 + 2, (COLS - 20) / 2, "Press any key to continue...");
  refresh();
  getch();
}

/**
 * Выбор опции.
 *
 * @param prompt строка сообщения.
 * @param count_opt количество опций.
 * @param options массив строк меню.
 *
 * @return Индекс выбранной опции.
 * @note Выводит список меню, у выбранного пункта инвертированы цвета.
 * ENTER подтвердить выбор и вернуть значение.
 */
int option_select(const char *prompt, int count_opt, const char **options) {
  int current_option = 0;
  int ch = 0;
  /* ENTER подтвердить выбор.  */
  while (ch != ENTER) {
    clear();
    attron(A_BOLD);
    addstr(prompt);
    attroff(A_BOLD);
    for (int i = 0; i < count_opt; ++i) {
      if (i == current_option) {
        attron(A_REVERSE); /* Инвертировать цвет для выбранной опции.  */
      }
      printw("%s\n", options[i]);
      if (i == current_option) {
        attroff(A_REVERSE); /* Отключить инвертирование цвета.  */
      }
    }
    refresh();

    /* Вверх вниз по пунктам меню.  */
    ch = getch();
    switch (ch) {
      case KEY_UP:
        current_option = (current_option + count_opt - 1) % count_opt;
        break;
      case KEY_DOWN:
        current_option = (current_option + 1) % count_opt;
        break;
    }
  }
  return current_option;
}
