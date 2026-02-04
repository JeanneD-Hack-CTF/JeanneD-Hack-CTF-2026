#include "dungeon.hh"
#include "flag.hh"
#include "player.h"
#include "ressources.h"
#include "window.h"

static void print_chapter(void) {
  Image *r1 = get_image("level3.chapter_three");
  Image *r2 = get_image("level3.the_dungeon");
  window_clear();
  fadein_image(r1);
  window_wait(200);
  fadeout_image(r1);
  fadein_image(r2);
  window_wait(200);
  fadeout_image(r2);
}

static void game_over(void) {
  Image *r = get_image("game_over");
  window_clear();
  fadein_image(r);
  window_wait(200);
  fadeout_image(r);
}

// Return 64-bit FNV-1a hash for string (NUL-terminated). See description:
// https://en.wikipedia.org/wiki/Fowler–Noll–Vo_hash_function
static unsigned int get_player_seed(Player *player) {
  long unsigned int hash = 14695981039346656037UL;
  for (size_t i = 0; (i < PLAYER_NAME_LENGTH && (player->name[i] != 0 && player->name[i] != '\n')); ++i) {
    hash ^= player->name[i];
    hash *= 1099511628211UL;
  }
  return (unsigned int)hash;
}

static int enter_dungeon(Player *player) {
  try {
    unsigned int seed = get_player_seed(player);
    Dungeon dungeon(seed);
    #if 0
    std::ostringstream stream;
    dungeon.display(stream);
    std::string dbg =  stream.str();
    fprintf(stderr, "%sseed: %ld\n", dbg.c_str(), seed);
    #endif
    int ch = dungeon.explore(player);
    if (ch < 0) {
      // Player died, show game over
      game_over();
    }
    return ch;
  } catch (const std::exception& ex) {
    std::cerr << "Error: " << ex.what() << std::endl;
    return -1;
  } catch (...) {
    return -1;
  }
}

static int explore_cave(Player *player) {
  std::string text =
      "As you step into the cave, the air grows cooler, and the whispers "
      "become\n"
      "louder. You navigate through the dark passage, your heart racing with\n"
      "anticipation. Suddenly, the cave opens up to reveal a massive stone "
      "door,\n"
      "covered in ancient runes.\n"
      "You realize this is the entrance to the dungeon.\n";

  Choices *choices = create_choices();
  choices_add(choices, "Attempt to decipher the runes on the door.");
  choices_add(choices, "Push the door open and enter the dungeon.");

  int ch = 0;
  while (ch != '0' && ch != '1') {
    ch = window_frame("Discovering the Dungeon",
                      get_image("level3.dungeon_entrance"), text.c_str(),
                      choices);
    switch (ch) {
      case '0':
        window_msg(
            "You study the runes carefully and manage to decipher a few,\n"
            "revealing hints about the dangers that lie ahead.");
        ch = 0;  // reset choice
        break;
      case '1':
        choices_dispose(choices);
        return enter_dungeon(player);
      default:
        if (IS_EXIT_KEY(ch)) {
          choices_dispose(choices);
          return -1;
        } else {
          window_msg("I did not understand what you are saying");
        }
    }
  }
  choices_dispose(choices);
  return 0;
}

static int deeper_into_forest(Player *player, int attempts) {
  std::string text;
  // Adjust the atmosphere based on the number of attempts
  if (attempts == 0) {
    text =
        "You venture deeper into the forest, the trees growing denser and the "
        "shadows\n"
        "darker. The howls fade into the distance, but you remain on high "
        "alert.\n"
        "The forest is a labyrinth, and you must navigate carefully to avoid "
        "getting\n"
        "lost.\n";
  } else if (attempts == 1) {
    text =
        "The forest feels more oppressive now. The trees seem to close in "
        "around you,\n"
        "and the whispers of the wind carry an unsettling tone. You can't "
        "shake the\n"
        "feeling that something is watching you.\n";
  } else if (attempts == 2) {
    text =
        "The atmosphere grows heavier with each step. Shadows flicker at the "
        "edge\n"
        "of your vision, and the whispers grow louder, almost as if they are\n"
        "beckoning you. You feel a chill run down your spine.\n";
  } else {
    text =
        "You can no longer ignore the cave. The whispers are now a cacophony, "
        "urging\n"
        "you to enter. The forest has become a maze of fear, and the cave's "
        "dark\n"
        "entrance looms before you, promising answers to the terror that "
        "surrounds you.\n";
  }

  Choices *choices = create_choices();
  choices_add(choices,
              "Explore the nearby cave that seems to beckon you with its dark "
              "entrance.");
  if (attempts < 3) {
    choices_add(
        choices,
        "Keep moving forward, determined to find a way out of the forest.");
  }

  int ch = 0;
  while (ch != '0' && (attempts > 2 || ch != '1')) {
    ch = window_frame("Deeper into the Forest", NULL, text.c_str(), choices);
    switch (ch) {
      case '0':
        choices_dispose(choices);
        return explore_cave(player);
      case '1':
        choices_dispose(choices);
        if (attempts < 3) {
          return deeper_into_forest(
              player,
              attempts + 1);  // Recursive call with incremented attempts
        } else {
          // If the player has ignored the cave too many times, force them to
          // enter
          window_msg(
              "You feel an overwhelming urge to enter the cave.\nYou have no "
              "choice now.");
          return explore_cave(player);
        }
      default:
        if (IS_EXIT_KEY(ch)) {
          choices_dispose(choices);
          return -1;
        } else {
          window_msg("I did not understand what you are saying");
        }
    }
  }
  choices_dispose(choices);
  return 0;
}

int venture_to_forest(Player *player) {
  std::string text =
      "You leave the village behind and step into the forest. The air is "
      "cool,\n"
      "and the sounds of nature surround you. As you walk, you notice a cave\n"
      "entrance partially hidden by vines and foliage.\n"
      "The whispers from the cave seem to call to you.\n";

  Choices *choices = create_choices();
  choices_add(choices, "Investigate the cave entrance.");
  choices_add(choices, "Continue deeper into the forest, ignoring the cave.");

  int ch = 0;
  while (ch != '0' && ch != '1') {
    ch = window_frame("Venture into the Forest", NULL, text.c_str(), choices);
    switch (ch) {
      case '0':
        choices_dispose(choices);
        return explore_cave(player);
      case '1':
        choices_dispose(choices);
        return deeper_into_forest(player, 0);
      default:
        if (IS_EXIT_KEY(ch)) {
          choices_dispose(choices);
          return -1;
        } else {
          window_msg("I did not understand what you are saying");
        }
    }
  }
  choices_dispose(choices);
  return 0;
}

int rest_in_village(Player *player) {
  std::string text =
      "You spend a few days in the village, resting and gathering supplies.\n"
      "The villagers share stories of the Cave of Whispers, a mysterious\n"
      "place said to hold secrets of the forest.\n"
      "You feel rejuvenated and ready for your next adventure.\n";

  Choices *choices = create_choices();
  choices_add(choices,
              "Ask the villagers for more information about the cave.");
  choices_add(choices, "Prepare your gear and head back to the forest.");

  int ch = 0;
  while (ch != '0' && ch != '1') {
    ch = window_frame("Resting in the Village", NULL, text.c_str(), choices);
    switch (ch) {
      case '0':
        window_msg(
            "The villagers tell you about the eerie whispers and flickering\n"
            "lights that have been seen near the cave. They warn you to be\n"
            "cautious.");
        ch = 0;  // reset choice
        break;
      case '1':
        choices_dispose(choices);
        return venture_to_forest(player);
      default:
        if (IS_EXIT_KEY(ch)) {
          choices_dispose(choices);
          return -1;
        } else {
          window_msg("I did not understand what you are saying");
        }
    }
  }
  choices_dispose(choices);
  return 0;
}

extern "C" EXPORT int enter_level(Player *player) {
#if 0
  play_audio(get_audio("level3.dungeon"), -1);  // Play forever
#endif
  print_chapter();
  return rest_in_village(player);
}

extern "C" EXPORT int leave_level(void) {
#if 0
  stop_audio();
#endif
  return 0;
}
