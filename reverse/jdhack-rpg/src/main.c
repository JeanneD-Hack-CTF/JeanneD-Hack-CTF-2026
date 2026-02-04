#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#include "debug.h"
#include "level_loader.h"
#include "player.h"
#include "random.h"
#include "ressources.h"
#include "window.h"

#ifdef DEBUG
#define GAME_VERSION ("Debug v0.1")
#else
#define GAME_VERSION ("Release v0.1")
#endif

static Player *create_player_menu() {
  window_clear();
  // Create player
  Player *player = create_player(window_prompt("Enter you name: "));
  int ch = 0;

  // Let player boost some of his caracteristics
  Choices *ch1 = create_choices();
  choices_add(ch1, "Force");
  choices_add(ch1, "Dexterity");
  while (ch != '0' && ch != '1') {
    ch = window_frame("Choose between Force or Dexterity", NULL,
                      "Select your path: Will you wield the might of brute "
                      "strength\n or the finesse of agile precision?",
                      ch1);
    LOG_INFO("%d pressed", ch);
    // User request exits
    if (IS_EXIT_KEY(ch)) {
      choices_dispose(ch1);
      player_dispose(player);
      return NULL;
    }
  }
  choices_dispose(ch1);
  // Apply choice
  if (ch == 0) {
    player->strength++;
  } else if (ch == 1) {
    player->dexterity++;
  }

  Choices *ch2 = create_choices();
  choices_add(ch2, "Intelligence");
  choices_add(ch2, "Charisma");
  ch = 0;
  while (ch != '0' && ch != '1') {
    ch = window_frame("Choose between Intelligence or Charisma", NULL,
                      "Decide your destiny: Will you harness the power of "
                      "keen\n intellect or the allure of captivating charm?",
                      ch2);
    LOG_INFO("%d pressed", ch);
    // User request exits
    if (IS_EXIT_KEY(ch)) {
      choices_dispose(ch2);
      player_dispose(player);
      return NULL;
    }
  }
  choices_dispose(ch2);
  if (ch == 0) {
    player->intellect++;
  } else if (ch == 1) {
    player->charisma++;
  }

  return player;
}

static Player *main_menu(void) {
  Image *r = get_image("banner");
  topdown_image(r);

  int cols = 0;
  int rows = 0;
  window_get_screen_size(&rows, &cols);

  // Show banner
  int x = (cols - get_line_length(r)) / 2;
  int y = rows / 3;

  // Print game version
  window_print(1, 1, GAME_VERSION);
  const char *msg = "[n] New Game      [c] Continue     [q] Quit";
  window_print(y + get_line_nb(r), (cols - strlen(msg)) / 2, msg);

  int ch = 0;
  Player *player = NULL;
  while (!IS_EXIT_KEY(ch) && player == NULL) {
    // Redraw the UI
    window_clear();
    window_print(1, 1, GAME_VERSION);
    for (int i = 0; i < get_line_nb(r); i++) {
      window_print(y + i - 1, x, get_nth_line(r, i));
    }
    window_print(y + get_line_nb(r), (cols - strlen(msg)) / 2, msg);
    // Get user choice
    ch = window_getch();
    switch (ch) {
      case 'n':
        // New game
        player = create_player_menu();
        break;
      case 'c':
        player = player_load(PLAYER_SAVE_FILE);
        if (player == NULL) {
          window_msg("No save found");
        }
        break;
      default:
        break;
    }
  }
  window_clear();
  return player;
}

static int play(Player *player, const char *directory) {
  LinkedList *levels = list_levels(directory);
  if (levels == NULL) {
    window_msg("Fail to load any levels");
    LOG_ERROR("Fail to load any levels");
    return -1;
  }
  Choices *choices = create_choices();
  ListIterator *iter = create_list_iterator(levels);
  while (iterator_has_next(iter)) {
    char *value = (char *)iterator_next(iter);
    char *filename = strrchr(value, '/');
    if (filename) {
      choices_add(choices, strdup(filename + 1));
    }
  }
  iterator_dispose(iter);

#if 0
  Audio *a = get_audio("title.screen");
#endif
  char *text =
      "Choose which level you want to play\n\n"
      "Press [q] to quit\n\n"
      "Press [b] to go back to the main menu";
  int ret = 0;
  bool run = true;
  while (run) {
    int ch = window_frame("Choose your level", NULL, text, choices);
    // User request exits
    if (IS_EXIT_KEY(ch)) {
      ret = -1;
      run = false;
    } else if (ch == 'b') {
      // Go back to the main menu
      ret = 0;
      run = false;
    } else if (('0' <= ch && ch <= '9') && ((ch - '0') < list_length(levels))) {
      char *name = (char *)list_get(levels, (ch - '0'));
// Clear window/sound between levels
#if 0
      stop_audio();
      set_audio_volume(MAX_VOLUME);
#endif
      window_clear();
      /*int res =*/run_level(name, player);
#if 0
      // Reduce the sound as the lobby music is quite loud
      set_audio_volume(MAX_VOLUME / 4);
      play_audio(a, -1);  // Play forever
#endif
      if (!player_is_alive(player)) {
        // Player is dead return to the lobby
        ret = 0;
        run = false;
      }
    } else {
      window_msg("I did not understand what you are saying");
    }
  }
  // Free string that were strdup
  for (int i = 0; i < choices_get_count(choices); ++i) {
    free((void *)choices_get(choices, i));
  }
  choices_dispose(choices);
  list_dispose(levels);
  return ret;
}

static void usage(void) {
  fprintf(stdout, "usage: jdhack-rpg [options]\n");
  fprintf(stdout, "\n");
  fprintf(stdout,
          "   --tick,-t     Integer value for the tick speed of the game.\n");
  fprintf(
      stdout,
      "   --levels,-l   Path to the levels directory (default: ./levels/)\n");
  fprintf(stdout, "   --no-sound    Disable sound (default: enable)\n");
  fprintf(stdout, "   --help, -h    Show this help and exits.\n");
  fprintf(stdout, "\n");
}

int main(int argc, char *argv[]) {
  // Some warning for duty reversers
  __asm(
      "jmp next;"
      ".string \""
      "*********************************************************\\n"
      "*                                                       *\\n"
      "* <!> REVERSE ENGINEERING THIS PROGRAM IS POINTLESS <!> *\\n"
      "*   All the flags are hidden into the levels. There is  *\\n"
      "*   no need to analyze this file. You are just gonna    *\\n"
      "*   waste your time!                                    *\\n"
      "*                           Continue at your own risk   *\\n"
      "*                                                       *\\n"
      "*********************************************************\\n"
      "\";"
      "next:");
  char *tick = NULL;
  char *directory = ".";  // Look into the current directory by default
  int sound = 1;
  // Parse command line options
  for (int i = 1; i < argc; ++i) {
    if (strcmp(argv[i], "--tick") == 0 || strcmp(argv[i], "-t") == 0) {
      if (i + 1 < argc) {
        tick = argv[++i];
      } else {
        fprintf(stderr, "Error: Argument required for '%s'\n", argv[i]);
        return 1;
      }
    } else if (strcmp(argv[i], "--levels") == 0 || strcmp(argv[i], "-l") == 0) {
      if (i + 1 < argc) {
        directory = argv[++i];
      } else {
        fprintf(stderr, "Error: Argument required for '%s'\n", argv[i]);
        return 1;
      }
    } else if (strcmp(argv[i], "--no-sound") == 0) {
      sound = 0;
    } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
      usage();
      return 0;
    } else {
      fprintf(stderr, "Error: Unknown Argument '%s'\n", argv[i]);
      return 1;
    }
  }

  if (tick) {
    for (char *p = tick; *p != 0; ++p) {
      if (!isdigit(*p)) {
        fprintf(stderr, "Error: Invalid tick value: %s\n", tick);
        return 1;
      }
    }
    // Convert the string to an integer
    int delay = atoi(tick);
    if (delay < 0) {
      fprintf(stderr, "Error: Invalid tick value: %s\n", tick);
      return 1;
    } else {
      if (!getenv("TICK")) {
        setenv("TICK", tick, 1);
      }
    }
  }
  // Enable sound or not based on options
  if (!getenv("SOUND")) {
    setenv("SOUND", sound ? "1" : "0", 1);
  }

  LOG_INFO("Starting game");
  if (window_init(FANCY_MODE) != 0) {
    fprintf(stderr,
            "Error: Cannot initialize ressources, likely an error with "
            "ncurses\n");
    fprintf(stderr,
            "Would you like to proceed anyway (things might not be working as "
            "expected) ? Y/n: ");
    fflush(stderr);
    int c = fgetc(stdin);
    if (c != 'Y') {
      return -1;
    }
    if (window_init(SIMPLE_MODE) != 0) {
      fprintf(stderr,
              "Error: Cannot initialize ressources even in fallback mode. "
              "Exiting\n");
      return -1;
    }
  }

  Player *player = NULL;
  bool run = true;
  // Seed random
  srand(time(NULL));
  while (run) {
    // If player is NULL it means we need to run the main menu
    if (player == NULL) {
#if 0
      // Reduce the sound as the lobby music is quite loud
      set_audio_volume(MAX_VOLUME / 4);
      Audio *a = get_audio("title.screen");
      play_audio(a, -1);  // Play forever
#endif
      player = main_menu();
      // Check if player ask to leave the game
      if (player == NULL) {
        run = false;
        break;
      }
    } else if (!player_is_alive(player)) {
      // Player is dead (probably from previous loss)
      player_dispose(player);
      player = NULL;
    } else {
      // Player exists and is alive
      player_save(player, PLAYER_SAVE_FILE);
      if (play(player, directory) == -1) {
        // User requested to quit
        player_dispose(player);
        player = NULL;
        run = false;
      }
    }
  }

#if 0
  stop_audio();
#endif
  window_deinit();
  ressources_deinit();
  LOG_INFO("Exiting");
  return 0;
}
