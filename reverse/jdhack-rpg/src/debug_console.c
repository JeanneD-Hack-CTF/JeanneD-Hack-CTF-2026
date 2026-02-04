#include "debug_console.h"

#include <curses.h>
#include <stdlib.h>
#include <string.h>

#include "ressources.h"
#include "player.h"
#include "debug.h"

#define CONSOLE_START_X 1
#define CONSOLE_START_Y 1
#define CONSOLE_HEIGHT 20
#define CONSOLE_WIDTH 64
#define COMMAND_WIDTH 32
#define MAX_COMMAND_ARGS 3

#ifdef DEBUG

typedef struct {
  WINDOW *display_win;
  WINDOW *input_win;
  char prompt_buffer[COMMAND_WIDTH];
  char *args[MAX_COMMAND_ARGS];  // Array to hold arguments
  int arg_count;                 // Number of arguments
  int should_run;                // Flag to control the console loop
} DebugConsole;

static void get_command(DebugConsole *console) {
  // Enable echoing of input characters
  echo();
  // Display a prompt
  mvwprintw(console->input_win, 1, 1, ">");
  // Refresh the window to show the box and prompt
  wrefresh(console->input_win);
  // Erase the previous content of the prompt
  memset(console->prompt_buffer, 0, sizeof(console->prompt_buffer));
  // Read input from the user
  mvwgetnstr(console->input_win, 1, 3, console->prompt_buffer, COMMAND_WIDTH);
  // Don't echo input
  noecho();
  // Clear previous command
  wclear(console->input_win);
  // Draw a box around the window
  box(console->input_win, 0, 0);
  // Refresh the window to show the box without prompt
  wrefresh(console->input_win);
}

static void show_ressources(DebugConsole *console) {
    LinkedList *ressources = get_ressources();
    if (ressources == NULL) {
        mvwprintw(console->display_win, 1, 2, "Fail to get ressources list");
        return; 
    }
    mvwprintw(console->display_win, 1, 2, "Ressources list:");
    size_t current_line = 2;
    ListIterator *iter = create_list_iterator(ressources);
    while (iterator_has_next(iter)) {
        // Paginate if needed
        if (current_line == CONSOLE_HEIGHT - 2) {
            mvwprintw(console->display_win, current_line, 2, "<Press a key to continue>");
            // Refresh the window to show the box and prompt
            wrefresh(console->display_win);
            getch();
            // Display header
            wclear(console->display_win);
            // Draw a box around the window
            box(console->display_win, 0, 0);
            mvwprintw(console->display_win, 1, 2, "Ressources list:");
            current_line = 2;
        }
        RawRessource *res = *(RawRessource **)iterator_next(iter);
        mvwprintw(console->display_win, current_line, 2, "- '%s' (%p)", res->name, res);
        ++current_line;
    }
    iterator_dispose(iter);
}

static void show_help(DebugConsole *console) {
    // Display a prompt
    mvwprintw(console->display_win, 1, 2, "Available commands:");
    mvwprintw(console->display_win, 2, 2, "help: Show this help");
    mvwprintw(console->display_win, 3, 2, "exit: Exit the console");
    mvwprintw(console->display_win, 4, 2, "ressources: Show the list of ressources");
    mvwprintw(console->display_win, 5, 2, "player: Show the current player information");
}

static void show_player(DebugConsole *console) {
  Player *player = get_current_player();
  if (player == NULL) {
    mvwprintw(console->display_win, 1, 2, "No current player");
    return; 
  }
  mvwprintw(console->display_win, 1,  2, "Current player:");
  mvwprintw(console->display_win, 2,  2, "- name: %s", player->name);
  mvwprintw(console->display_win, 3,  2, "- HP: %d", player->HP);
  mvwprintw(console->display_win, 4,  2, "- Strength: %d", player->strength);
  mvwprintw(console->display_win, 5,  2, "- Dexterity: %d", player->dexterity);
  mvwprintw(console->display_win, 6,  2, "- Intellect: %d", player->intellect);
  mvwprintw(console->display_win, 7,  2, "- Charisma: %d", player->charisma);
  mvwprintw(console->display_win, 8,  2, "- Luck: %d", player->luck);
  mvwprintw(console->display_win, 9,  2, "- XP: %d", player->xp);
}

static void handle_command(DebugConsole *console) {
  // Clear previous command
  wclear(console->display_win);
  // Draw a box around the window
  box(console->display_win, 0, 0);
  // Refresh the window to show the box without prompt
  wrefresh(console->display_win);

  char *command = console->args[0];
  if (strcmp(command, "help") == 0) {
    show_help(console);
  } else if (strcmp(command, "exit") == 0) {
    console->should_run = 0;  // Set the flag to stop the console
  } else if (strcmp(command, "ressources") == 0) {
    show_ressources(console);
  } else if (strcmp(command, "player") == 0) {
    show_player(console);
  } else {
    mvwprintw(console->display_win, 1, 2, "Unknown command: '%s'", command);
  }
  // Refresh the window to show the box and prompt
  wrefresh(console->display_win);
}

static void parse_command(DebugConsole *console) {
  char *command = strtok(console->prompt_buffer, " ");  // Get the command
  console->arg_count = 0;                               // Reset argument count
  if (command) {
    // Store the command
    console->args[console->arg_count++] = command;
    // Parse the arguments
    while ((command = strtok(NULL, " ")) != NULL &&
           console->arg_count < MAX_COMMAND_ARGS) {
      console->args[console->arg_count++] = command;
    }
  }
  // Call the callback with the command
  if (console->arg_count > 0) {
    handle_command(console);
  }
}

DebugConsole *create_console(void) {
  DebugConsole *console = (DebugConsole *)malloc(sizeof(DebugConsole));
  if (console == NULL) {
    return NULL;  // Memory allocation failed
  }

  console->display_win =
      newwin(CONSOLE_HEIGHT, CONSOLE_WIDTH, CONSOLE_START_Y, CONSOLE_START_X);
  if (console->display_win == NULL) {
    free(console);
    return NULL;  // Window creation failed
  }

  console->input_win = newwin(
      3, CONSOLE_WIDTH, CONSOLE_START_Y + CONSOLE_HEIGHT, CONSOLE_START_X);
  if (console->input_win == NULL) {
    delwin(console->display_win);
    free(console);
    return NULL;  // Window creation failed
  }

  // Draw boxes around the windows
  box(console->display_win, 0, 0);
  box(console->input_win, 0, 0);
  wrefresh(console->display_win);
  wrefresh(console->input_win);

  console->should_run = 1;  // Initialize the run flag
  return console;
}

void console_dispose(DebugConsole *console) {
  if (console) {
    wclear(console->input_win);
    wclear(console->display_win);
    wrefresh(console->display_win);
    wrefresh(console->input_win);
    delwin(console->display_win);
    delwin(console->input_win);
    free(console);
  }
}

int launch_debug_console(void) {
  DebugConsole *console = create_console();
  if (console == NULL) {
    LOG_ERROR("Fail to Initialize debug console");
    return -1;
  }
  while (console->should_run) {
    get_command(console);
    parse_command(console);  // Parse the command from the prompt buffer
  }
  console_dispose(console);
  return 0;
}

#endif  // !DEBUG
