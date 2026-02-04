#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "player.h"
#include "random.h"
#include "ressources.h"
#include "window.h"

// The original flag is C0ngrAtsY0u5urvivEdL3v3l0ne
// which is then xor with 1 to give
#define FLAG "B1ofs@urX1t4tswhwDeM2w2m1od"

static void print_chapter(void) {
  Image *r1 = get_image("level1.chapter_one");
  Image *r2 = get_image("level1.the_forest");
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

static char *enc(char *str) {
  char *ptr = str;
  while (*ptr != 0) {
    *ptr = (*ptr) ^ 1;
    ++ptr;
  }
  return str;
}

EXPORT int attack_by_wolves(int details) {
  char *text = NULL;
  if (details == 1) {
    text =
        "You close your eyes, trying to dismiss the sounds as figments of "
        "your\n"
        "imagination. The warmth of the fire lulls you back to sleep, but the "
        "howls\n"
        "grow louder, echoing in your dreams.\n\n"
        "You drift into a restless sleep, the howls of wolves haunting your "
        "dreams. \n"
        "Suddenly, you are jolted awake by a chilling growl. Before you can "
        "react, a \n"
        "pack of wolves emerges from the shadows, their eyes glinting with "
        "hunger. \n"
        "You scramble to your feet, but it's too late. The last thing you see "
        "is the\n"
        "flash of teeth before darkness envelops you.\n";
  } else if (details == 2) {
    text =
        "Nobody opens the door and the wolves starts to attack you. You try to "
        "defend\n"
        "youself but it worthless... One of the wolves jump on you and put you "
        "on the\n"
        "floor while the other one start to bite you...\n";
  } else {
    text =
        "You drift into a restless sleep, the howls of wolves haunting your "
        "dreams. \n"
        "Suddenly, you are jolted awake by a chilling growl. Before you can "
        "react, a \n"
        "pack of wolves emerges from the shadows, their eyes glinting with "
        "hunger. \n"
        "You scramble to your feet, but it's too late. The last thing you see "
        "is the\n"
        "flash of teeth before darkness envelops you.\n";
  }
  Choices *choices = create_choices();
  choices_add(choices, "You have been devoured by the wolves.");
  int ch = window_frame("The Wolves Attack", get_image("level1.wolves"), text,
                        choices);
  // Show the game over unless player quit
  if (!IS_EXIT_KEY(ch)) {
    game_over();
  }
  choices_dispose(choices);
  return -1;
}

EXPORT int explore_cave(void) {
  char *text =
      "You start exploring the cave but the lack of light stops you\n"
      "from going further. You decide it's better to go back to the\n"
      "deep forest.\n";

  Choices *choices = create_choices();
  choices_add(choices, "Leave the cave and get back into the deep forest.");

  int ch = 0;
  while (ch != '0') {
    ch = window_frame("The Dark Cave", NULL, text, choices);
    switch (ch) {
      case '0':
        break;
      default:
        // User request exits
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

EXPORT int enter_village(char *secret) {
  char buffer[1024] = {0};
  snprintf(buffer, 1024, "Congratulations! You can validate with\nJDHACK{%s}",
           secret);
  window_msg(buffer);
  return 0;
}

EXPORT int keep_moving_forward(void) {
  char *text =
      "You manage to get out of the forest and stumble accross a small "
      "village.\n"
      "However the wolves are behind you so you run as quickly as you can to "
      "the\n"
      "entry door of the village which is closed. You knock at the door with "
      "all\n"
      "of your remaing strength until someone yield at you: \n\n"
      " \"What is the secret code ?\"\n";

  Choices *choices = create_choices();
  choices_add(choices, "Give the code to enter the village.");

  int ch = 0;
  while (ch != '0' && ch != '1') {
    ch = window_frame("The Village", get_image("level1.wooden_door"), text,
                      choices);
    switch (ch) {
      case '0':
        window_clear();
        char *flag = window_prompt("What is the secret code: ");
        char *secret = enc(strdup(flag));
        if (strncmp(FLAG, secret, sizeof(FLAG)) == 0) {
          choices_dispose(choices);
          free(secret);
          return enter_village(flag);
        } else {
          choices_dispose(choices);
          free(secret);
          return attack_by_wolves(2);
        }
      default:
        // User request exits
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

EXPORT int deeper_into_forest(void) {
  char *text =
      "You venture deeper into the forest, the trees growing denser and the "
      "shadows\n"
      "darker. The howls fade into the distance, but you remain on high alert. "
      "The\n"
      "forest is a labyrinth, and you must navigate carefully to avoid getting "
      "lost.\n";

  Choices *choices = create_choices();
  choices_add(
      choices,
      "Explore a nearby cave that seems to beckon you with its dark entrance.");
  choices_add(
      choices,
      "Keep moving forward, determined to find a way out of the forest.");

  int ch = 0;
  while (ch != '0' && ch != '1') {
    ch = window_frame("Deeper into the Forest", NULL, text, choices);
    switch (ch) {
      case '0':
        if (explore_cave() == -1) {
          choices_dispose(choices);
          return -1;
        }
        ch = 0;  // reset choice
        break;
      case '1':
        choices_dispose(choices);
        return keep_moving_forward();
      default:
        // User request exits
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

EXPORT int following_stream(void) {
  char *text =
      "You decide to follow the sound of the nearby stream, believing it may "
      "lead\n"
      "you to civilization. The gentle gurgling of water is soothing, and you "
      "feel\n"
      "a sense of hope as you navigate through the underbrush.\n\n"
      "As you walk, the trees close in, and the path becomes unclear. The "
      "soothing\n"
      "sound of the stream fades, replaced by an unsettling silence. Panic "
      "rises as\n"
      "you realize you're lost. Taking a deep breath, you decide to turn back, "
      "\n"
      "retracing your steps in hopes of finding your way home.\n";

  Choices *choices = create_choices();
  choices_add(choices, "Go back to the campfire.");

  int ch = 0;
  while (ch != '0') {
    ch = window_frame("Following the Stream", NULL, text, choices);
    switch (ch) {
      case '0':
        break;
      default:
        // User request exits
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

EXPORT int packing_up_and_leaving(void) {
  char *text =
      "After your fruitless search, you return to your camp, feeling a sense "
      "of \n"
      "relief wash over you. You sit by the fire, contemplating the strange "
      "noises.\n"
      "As you prepare to settle down for the night, you hear the howls again, "
      "closer\n"
      "this time.\n\n"
      "Realizing the danger, you quickly pack your belongings-your dagger, the "
      "\n"
      "tattered map, and the remaining bread. The forest feels alive with "
      "menace,\n"
      "and you know you must leave before it's too late.\n";

  Choices *choices = create_choices();
  choices_add(choices,
              "Head deeper into the forest, hoping to find a safer route away "
              "from\nthe wolves.");
  choices_add(choices,
              "Follow the sound of a nearby stream, believing it may lead "
              "you\nto civilization.");

  int ch = 0;
  while (ch != '0' && ch != '1') {
    ch = window_frame("Packing Up and Leaving", NULL, text, choices);
    if (ch == '0') {
      choices_dispose(choices);
      return deeper_into_forest();
    } else if (ch == '1') {
      if (following_stream() == -1) {
        choices_dispose(choices);
        return -1;
      }
      ch = 0;  // reset choice
    } else {
      // User request exits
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

EXPORT int searching_for_the_noise(void) {
  char *text =
      "You rise quietly, careful not to disturb the embers of your fire. The "
      "forest\n"
      "is alive with sounds-crickets chirping, leaves rustling, and the "
      "occasional\n"
      "snap of a twig. You tread softly, moving toward the direction of the "
      "noise.\n\n"
      "As you venture deeper into the woods, you scan your surroundings, heart "
      "\n"
      "racing. You peer behind trees and bushes, but find nothing but shadows "
      "and \n"
      "the occasional startled rabbit. The noise fades, leaving only the sound "
      "of \n"
      "your own breathing.\n";

  Choices *choices = create_choices();
  choices_add(choices,
              "You press on, determined to uncover the source of the noise.");
  choices_add(choices,
              "You decide it's best to return to your camp and get some rest.");

  int ch = 0;
  while (ch != '0' && ch != '1') {
    ch = window_frame("Searching for the Noise", NULL, text, choices);
    switch (ch) {
      case '0':
        choices_dispose(choices);
        return packing_up_and_leaving();
      case '1':
        choices_dispose(choices);
        return attack_by_wolves(0);
      default:
        // User request exits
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

EXPORT int awaken_in_forest(void) {
  char *text =
      "You awaken to the sound of rustling leaves and distant howls echoing "
      "through \n"
      "the dense forest. The flickering embers of your small campfire cast "
      "eerie\n"
      "shadows around you, illuminating the rough bark of the trees that "
      "surround\n"
      "your makeshift shelter. The night air is cool, and a sense of unease "
      "settles \n"
      "in your stomach.\n";

  Choices *choices = create_choices();
  choices_add(choices,
              "You decide to investigate the source of the noise, feeling a "
              "mix of\ncuriosity and caution.");
  choices_add(choices, "You choose to ignore it and try to go back to sleep.");

  int ch = 0;
  while (ch != '0' && ch != '1') {
    ch = window_frame("Awakening in the Forest", get_image("level1.firecamp"),
                      text, choices);
    switch (ch) {
      case '0':
        choices_dispose(choices);
        return searching_for_the_noise();
      case '1':
        choices_dispose(choices);
        return attack_by_wolves(1);
      default:
        // User request exits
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

EXPORT int enter_level(Player *player) {
#if 0
  play_audio(get_audio("level1.forest"), -1);  // Play forever
#endif
  print_chapter();
  return awaken_in_forest();
}

EXPORT int leave_level(void) {
#if 0
  stop_audio();
#endif
  return 0;
}
