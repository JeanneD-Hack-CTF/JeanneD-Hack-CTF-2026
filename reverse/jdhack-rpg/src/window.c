#include "window.h"

#include <ctype.h>
#include <curses.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "debug.h"
#include "debug_console.h"
#include "raw_ressources.h"
#include "utils.h"

// Global variable to store the current mode
static int current_mode = -1;

// --- Private window API ------------------------------------------------------

int window_init_fancy(void) {
  LOG_INFO("Initializing ncurses");
  // Start window mode, use newterm instead of initscr as man page says:
  //
  //  A program that outputs to more than one terminal should use the newterm
  //  routine for each terminal instead of initscr.  A program that needs to
  //  inspect capabilities, so it  can  continue  to  run in a line-oriented
  //  mode if the terminal cannot support a screen-oriented program, would also
  //  use newterm.
  //
  if (newterm(NULL, stdout, stdin) == NULL) {
    LOG_ERROR("Fail to initialize ncurses");
    return -1;
  }
  // Disable line buffering
  cbreak();
  // Don't echo input
  noecho();
  if (has_colors() == FALSE) {
    LOG_DEBUG("Your terminal does not support color");
  } else {
    start_color();
    // Define color pairs
    init_pair(1, COLOR_RED, COLOR_BLACK);
    init_pair(2, COLOR_GREEN, COLOR_BLACK);
    init_pair(3, COLOR_BLUE, COLOR_BLACK);
  }

  // Enable special keys
  keypad(stdscr, TRUE);
  // Hide the cursor
  curs_set(0);

  if (ressources_init(RC_TYPE_ALL) != 0) {
    LOG_ERROR(
        "Cannot initialize ressources, likely an error with audio/ncurses");
    endwin();
    return -1;
  }
  return 0;
}

int window_init_simple(void) {
  if (ressources_init(RC_TYPE_IMG) != 0) {
    LOG_ERROR("Cannot initialize ressources");
    return -1;
  }
  return 0;
}

// --- window API --------------------------------------------------------------

int window_init(int mode) {
  int ret = -1;
  switch (mode) {
    case FANCY_MODE:
      ret = window_init_fancy();
      break;
    case SIMPLE_MODE:
      ret = window_init_simple();
      break;
    default:
      LOG_ERROR("Unsupported mode: %d", mode);
      break;
  }
  if (ret == 0) {
    // Update the current mode on success
    current_mode = mode;
  }
  return ret;
}

void window_get_screen_size(int *rowptr, int *colptr) {
  if (current_mode == FANCY_MODE) {
    int row = 0;
    int col = 0;
    getmaxyx(stdscr, row, col);
    *rowptr = row;
    *colptr = col;
  } else {
    // Default value
    *rowptr = 50;
    *colptr = 80;
  }
}

void window_deinit() {
  switch (current_mode) {
    case FANCY_MODE:
      // End window mode
      endwin();
      break;
    case SIMPLE_MODE:
      // Nothing for now
      break;
    default:
      LOG_ERROR("Unsupported mode: %d", current_mode);
      break;
  }
  LOG_INFO("Deinitializing window");
}

void window_print(int y, int x, const char *str) {
  if (current_mode == FANCY_MODE) {
    // Print string at (y, x)
    mvprintw(y, x, "%s", str);
    // Refresh the screen
    refresh();
  } else {
    fputs(str, stdout);
    fputc('\n', stdout);
  }
}

int window_getch() {
  // Get user input
  int ch = -1;
  if (current_mode == FANCY_MODE) {
    ch = getch();
#ifdef DEBUG
    while (ch == 'x') {
      launch_debug_console();
      ch = getch();
    }
#endif  // !DEBUG
  } else if (current_mode == SIMPLE_MODE) {
    ch = fgetc(stdin);
    int ret = ch;
    // Eat remaining characters
    while (ret != EOF && ret != '\n') {
      ret = fgetc(stdin);
    }
  }
  return ch;
}

void window_clear() {
  if (current_mode == FANCY_MODE) {
    // Clear the screen
    clear();
    refresh();
    // Flush input buffer
    flushinp();
  } else {
    // @TODO: is there a better way of doing this
    fprintf(stdout, "\e[1;1H\e[2J");
  }
}

// --- Game UI API -------------------------------------------------------------
// This is the High Level API

static void print_image_simple(Image *r) {
  // Display the image
  for (int i = 1; i < get_line_nb(r); i++) {
    fputs(get_nth_line(r, i), stdout);
    fputc('\n', stdout);
  }
}

#define PROMPT_BUFFER_SIZE (64)
// Static prompt buffer to avoid allocating for every prompt
static char prompt_buffer[PROMPT_BUFFER_SIZE] = {0};

static char *window_prompt_fancy(const char *msg) {
  int row = 0;
  int col = 0;
  getmaxyx(stdscr, row, col);
  int height = 4;
  int width = PROMPT_BUFFER_SIZE + 4;
  int start_y = (row - height) / 2;
  int start_x = (col - width) / 2;

  // Enable echoing of input characters
  echo();
  WINDOW *input_win = newwin(height, width, start_y, start_x);
  if (input_win == NULL) {
    return NULL;
  }
  // Draw a box around the input window
  wborder(input_win, '|', '|', '-', '-', '+', '+', '+', '+');
  // box(input_win, 0, 0);

  // Display a prompt
  mvwprintw(input_win, 1, 1, msg);
  mvwprintw(input_win, 2, 1, ">");

  // Refresh the window to show the box and prompt
  wrefresh(input_win);
  // Erase the previous content of the prompt
  memset(prompt_buffer, 0, sizeof(prompt_buffer));
  // Read input from the user
  mvwgetnstr(input_win, 2, 3, prompt_buffer, sizeof(prompt_buffer) - 1);
  // Clean up
  delwin(input_win);
  // Don't echo input
  noecho();
  refresh();
  return prompt_buffer;
}

static char *window_prompt_simple(const char *msg) {
  fputs(msg, stdout);
  fputc('\n', stdout);
  fflush(stdout);
  return fgets(prompt_buffer, PROMPT_BUFFER_SIZE - 1, stdin);
}

char *window_prompt(const char *msg) {
  switch (current_mode) {
    case FANCY_MODE:
      return window_prompt_fancy(msg);
    case SIMPLE_MODE:
      return window_prompt_simple(msg);
    default:
      LOG_ERROR("Unsupported mode: %d", current_mode);
      break;
  }
  return NULL;
}

static void window_msg_fancy(const char *msg) {
  int row = 0;
  int col = 0;
  getmaxyx(stdscr, row, col);
  size_t line_count = 0;
  char **lines = split_string_into_lines(msg, &line_count);
  if (lines == NULL) {
    return;
  }
  line_count++;
  int height = 3 + line_count;
  int width = PROMPT_BUFFER_SIZE + 4;
  int start_y = (row - height) / 2;
  int start_x = (col - width) / 2;

  // Enable echoing of input characters
  WINDOW *input_win = newwin(height, width, start_y, start_x);
  if (input_win == NULL) {
    for (int i = 0; i < line_count - 1; ++i) {
      free(lines[i]);
    }
    free(lines);
    return;
  }
  // Draw a box around the input window
  // wborder(input_win, '|', '|', '-', '-', '+', '+', '+', '+');
  box(input_win, 0, 0);

  // Display a prompt
  for (int i = 0; i < line_count - 1; ++i) {
    mvwprintw(input_win, i + 1, 2, lines[i]);
    free(lines[i]);
  }
  free(lines);
  mvwprintw(input_win, line_count + 1, 2, "Press any key to continue");
  // Refresh the window to show the box and prompt
  wrefresh(input_win);
  // Wait for user confirmation
  window_getch();
  // Clean up
  delwin(input_win);
  refresh();
}

static void window_msg_simple(const char *msg) {
  fputs(msg, stdout);
  fputs("\nPress any key to continue: ", stdout);
  fflush(stdout);
  int ch = fgetc(stdin);
  // Eat remaining characters
  while (ch != EOF && ch != '\n') {
    ch = fgetc(stdin);
  }
}

void window_msg(const char *msg) {
  switch (current_mode) {
    case FANCY_MODE:
      return window_msg_fancy(msg);
    case SIMPLE_MODE:
      return window_msg_simple(msg);
    default:
      LOG_ERROR("Unsupported mode: %d", current_mode);
      break;
  }
}

static WINDOW *create_win(int height, int width, int start_y, int start_x) {
  // Create a new window
  WINDOW *win = newwin(height, width, start_y, start_x);
  if (win != NULL) {
    // Draw a box around the window
    wborder(win, '|', '|', '=', '-', '+', '+', '+', '+');
  }
  return win;
}

int window_frame_fancy(const char *title, Image *image, const char *text,
                       Choices *choices) {
  if (title == NULL || text == NULL || choices == NULL) {
    return -1;
  }
  window_clear();
  size_t line_count = 0;
  char **lines = split_string_into_lines(text, &line_count);
  if (lines == NULL) {
    return -1;
  }
  line_count++;

  int row = 0;
  int col = 0;
  getmaxyx(stdscr, row, col);
  int choices_nb = choices_get_count(choices);
  // Compute the total height required, adding borders
  int height = (1 + 2) + (image != NULL ? get_line_nb(image) + 2 : 0) +
               (line_count + 2) + ((choices_nb * 2) + 2);
  int start_y = (row - height) / 2;
  int start_x = (col - UI_WIDTH) / 2;

  // Create the title window
  WINDOW *title_win = create_win(3, UI_WIDTH, start_y, start_x);
  mvwprintw(title_win, 1, 2, title);
  wrefresh(title_win);
  start_y += 2;

  // Create the image window if necessary
  WINDOW *image_win = NULL;
  if (image != NULL) {
    image_win = create_win(get_line_nb(image) + 2, UI_WIDTH, start_y, start_x);
    // Display the image centered
    for (int i = 1; i < get_line_nb(image); i++) {
      mvwprintw(image_win, i, (UI_WIDTH - get_line_length(image)) / 2, "%s",
                get_nth_line(image, i));
    }
    wrefresh(image_win);
    start_y += get_line_nb(image) + 1;
  }

  // Create the text window
  WINDOW *text_window = create_win(line_count + 2, UI_WIDTH, start_y, start_x);
  for (int i = 0; i < line_count - 1; ++i) {
    mvwprintw(text_window, i + 1, 2, lines[i]);
    free(lines[i]);
  }
  free(lines);
  wrefresh(text_window);
  start_y += line_count + 1;

  // Create the choices window
  int cursor_y = 0;
  // Compute the required number of lines for the choices box
  size_t cursor_lines = 0;
  for (int i = 0; i < choices_nb; ++i) {
    cursor_lines += count_newlines(choices_get(choices, i)) + 1;
  }

  WINDOW *choices_window =
      create_win(cursor_lines + 2, UI_WIDTH, start_y, start_x);
  for (int i = 0; i < choices_nb; ++i) {
    // Print the index in red
    wattron(choices_window, COLOR_PAIR(1));
    mvwprintw(choices_window, cursor_y + 1, 1, " [%d]", i);
    wattroff(choices_window, COLOR_PAIR(1));
    // Print choices
    const char *choice = choices_get(choices, i);
    size_t nl = count_newlines(choice);
    // Print the rest of the string in the default color
    if (nl == 0) {  // Single line choice
      mvwprintw(choices_window, cursor_y + 1, 1 + 4, " %s", choice);
      cursor_y++;
    } else {
      lines = split_string_into_lines(choice, &nl);
      if (lines == NULL) {
        return -1;
      }
      for (int j = 0; j < nl; ++j) {
        mvwprintw(choices_window, cursor_y + j + 1, 1 + 4, " %s", lines[j]);
        free(lines[j]);
      }
      free(lines);
      cursor_y += nl;
    }
  }
  wrefresh(choices_window);

  int choice = window_getch();

  delwin(title_win);
  if (image_win != NULL) {
    delwin(image_win);
  }
  delwin(text_window);
  delwin(choices_window);

  return choice;
}

static int window_frame_simple(const char *title, Image *image,
                               const char *text, Choices *choices) {
  if (title == NULL || text == NULL || choices == NULL) {
    return -1;
  }
  window_clear();
  fputs(title, stdout);
  fputc('\n', stdout);
  // Display the image
  print_image_simple(image);
  fputc('\n', stdout);
  fputs(text, stdout);
  fputc('\n', stdout);

  int choices_nb = choices_get_count(choices);
  for (int i = 0; i < choices_nb; ++i) {
    // Print choices
    fprintf(stdout, "[%d] - %s\n", i, choices_get(choices, i));
  }

  fputs("> ", stdout);
  fflush(stdout);
  return window_getch();
}

int window_frame(const char *title, Image *image, const char *text,
                 Choices *choices) {
  switch (current_mode) {
    case FANCY_MODE:
      return window_frame_fancy(title, image, text, choices);
    case SIMPLE_MODE:
      return window_frame_simple(title, image, text, choices);
    default:
      LOG_ERROR("Unsupported mode: %d", current_mode);
      break;
  }
  return -1;
}

// --- Animation API -----------------------------------------------------------

#define DEFAULT_TICK_DELAY (10000)

static int global_tick_delay = -1;

static int get_tick_delay() {
  if (global_tick_delay == -1) {
    // Get the environment variable
    const char *delay_str = getenv("TICK");
    // Check if the environment variable is set
    if (delay_str == NULL) {
      global_tick_delay = DEFAULT_TICK_DELAY;
      LOG_DEBUG("TICK is not set. Using default value of %d",
                global_tick_delay);
      return global_tick_delay;
    }
    // Convert the string to an integer
    int delay = atoi(delay_str);
    if (delay < 0) {
      LOG_ERROR("Invalid TICK value: %s", delay_str);
      global_tick_delay = DEFAULT_TICK_DELAY;
    } else {
      global_tick_delay = delay;
    }
  }
  return global_tick_delay;
}

void window_wait(int tick) {
  if (current_mode != FANCY_MODE) {
    return;
  }
  usleep(get_tick_delay() * tick);
}

void fadeout_image(Image *r) {
  if (current_mode != FANCY_MODE) {
    print_image_simple(r);
    return;
  }
  // Center the cursor
  int cols = 0;
  int rows = 0;
  window_get_screen_size(&rows, &cols);
  int x = (cols - get_line_length(r)) / 2;
  int y = rows / 3;
  int delay = get_tick_delay() / 10;

  // Print images
  for (int i = 0; i < get_line_nb(r); i++) {
    window_print(y + i, x, get_nth_line(r, i));
  }

  // Fade out the image
  for (int i = 0; i < get_tick_delay(); ++i) {
    int rx = (rand() % get_line_length(r));
    int ry = (rand() % get_line_nb(r));
    int c = get_nth_line(r, ry)[rx];
    while (!isascii(c) || c == ' ') {
      rx = (rand() % get_line_length(r));
      ry = (rand() % get_line_nb(r));
      c = get_nth_line(r, ry)[rx];
    }
    window_print(y + ry, x + rx, " ");
    if (i <= delay) {
      usleep(delay - i);
    }
  }
}

void fadein_image(Image *r) {
  if (current_mode != FANCY_MODE) {
    print_image_simple(r);
    return;
  }
  // Center the cursor
  int cols = 0;
  int rows = 0;
  window_get_screen_size(&rows, &cols);
  int x = (cols - get_line_length(r)) / 2;
  int y = rows / 3;
  int delay = get_tick_delay() / 10;

  // Fade in the image
  for (int i = 0; i < get_tick_delay(); ++i) {
    char buff[2] = {0};
    int rx = (rand() % get_line_length(r));
    int ry = (rand() % get_line_nb(r));
    int c = get_nth_line(r, ry)[rx];
    while (!isascii(c) || c == ' ') {
      rx = (rand() % get_line_length(r));
      ry = (rand() % get_line_nb(r));
      c = get_nth_line(r, ry)[rx];
    }
    buff[0] = c;
    window_print(y + ry, x + rx, buff);
    if (i <= delay) {
      usleep(delay - i);
    }
  }
}

void topdown_image(Image *r) {
  if (current_mode != FANCY_MODE) {
    print_image_simple(r);
    return;
  }
  int cols = 0;
  int rows = 0;
  window_get_screen_size(&rows, &cols);

  // Show banner
  int x = (cols - get_line_length(r)) / 2;
  int y = 0;

  // Main animation loop
  while (y < rows / 3) {
    window_clear();
    for (int i = 0; i < get_line_nb(r); i++) {
      window_print(y + i, x, get_nth_line(r, i));
    }

    y++;
    usleep(get_tick_delay() * 3);
  }
}
