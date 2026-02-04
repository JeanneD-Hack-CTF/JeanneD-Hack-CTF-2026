#include <string.h>

#include "player.h"
#include "random.h"
#include "ripemd160.h"
#include "utils.h"
#include "window.h"

// Global variables
static unsigned char has_slept = 0;
static unsigned char has_speaked_to_villagers = 0;
static unsigned char has_explored_house = 0;
static char solution[] = {0xe1, 0x51, 0x67, 0x57, 0xd5, 0x87, 0x9a,
                          0x29, 0x61, 0xbf, 0x5d, 0xfd, 0x44, 0x13,
                          0x7e, 0x75, 0xef, 0x0f, 0xf5, 0xfa};
static Player *player_ref = NULL;

static void print_chapter(void) {
  Image *r1 = get_image("level2.chapter_two");
  Image *r2 = get_image("level2.the_village");
  window_clear();
  fadein_image(r1);
  window_wait(200);
  fadeout_image(r1);
  fadein_image(r2);
  window_wait(200);
  fadeout_image(r2);
}

static int visit_village(void);
static int morning_in_village(void);
static int tavern_game(void);
static int play_game(void);
static int explore_village(void);
static int sleep_in_stable(void);
static int investigate_houses(void);
static int talk_to_villagers(void);

static int visit_village(void) {
  char *text =
      "After barely escaping the wolves, You enter into a desolate village "
      "under the\n"
      "cover of night. The moon casts an eerie glow over the dilapidated "
      "buildings, \n"
      "and a chilling wind whistles through the empty streets. The faint sound "
      "of \n"
      "distant howls echoes in the darkness, sending shivers down your spine. "
      "\n"
      "You spot a stable nearby, its door slightly ajar, and decide to seek "
      "shelter\n"
      "for the night.\n";

  Choices *choices = create_choices();
  choices_add(
      choices,
      "You cautiously enter the stable and find a spot on the floor to sleep.");
  choices_add(
      choices,
      "You choose to explore the village despite the unsettling atmosphere.");

  int ch = 0;
  while (ch != '0' && ch != '1') {
    ch = window_frame("Visit the Village", get_image("level2.village_night"),
                      text, choices);
    switch (ch) {
      case '0':
        choices_dispose(choices);
        return sleep_in_stable();  // Proceed to sleep in the stable
      case '1':
        choices_dispose(choices);
        return explore_village();  // Explore the village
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

static int morning_in_village(void) {
  char *text =
      "You awaken to the sound of crows cawing and the first light of dawn "
      "breaking\n"
      "through the cracks in the stable. The village looks even more desolate "
      "in\n"
      "the daylight, with shadows lurking in every corner. You feel a sense of "
      "\n"
      "urgency to find a weapon before you leave this forsaken place. You "
      "remember\n"
      "the tavern from last night and decide to check it out.\n";

  Choices *choices = create_choices();
  choices_add(choices,
              "You head to the tavern to see if you can find someone to "
              "play\na game for a sword.");
  choices_add(choices,
              "You choose to explore the village further before heading to the "
              "tavern.");

  int ch = 0;
  while (ch != '0' && ch != '1') {
    ch = window_frame("Morning in the Village", get_image("level2.village_day"),
                      text, choices);
    switch (ch) {
      case '0':
        choices_dispose(choices);
        return tavern_game();  // Proceed to the tavern game
      case '1':
        choices_dispose(choices);
        return explore_village();  // Explore the village further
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

static int tavern_game(void) {
  char *text =
      "You enter the tavern, the atmosphere is thick with tension. The "
      "flickering\n"
      "candlelight casts long shadows on the walls, and the few patrons eye "
      "you\n"
      "warily. You approach a table where a grizzled man sits, challenging "
      "anyone\n"
      "to a game. He claims that the winner will receive a fine sword, a "
      "necessary\n"
      "tool for your journey.\n";

  Choices *choices = create_choices();
  choices_add(choices,
              "You accept the challenge and sit down to play against the "
              "grizzled man.");
  choices_add(
      choices,
      "You decide to leave the tavern and explore the village further.");

  int ch = 0;
  while (ch != '0' && ch != '1') {
    ch = window_frame("Tavern Challenge", get_image("level2.tavern"), text,
                      choices);
    switch (ch) {
      case '0':
        choices_dispose(choices);
        return play_game();  // Proceed to play the game
      case '1':
        choices_dispose(choices);
        return explore_village();  // Explore the village further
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

static int game_outcome(char *player_choices) {
  char *text = NULL;
  Choices *choices = create_choices();
  Image *img = NULL;
  if (player_choices == NULL) {
    // Player loose
    choices_add(choices, "Leave the tavern");
    text =
        "You reveal your card to the grizzled man but he got a better one...\n"
        "You loosed the game\n";
  } else {
    // Player win
    choices_add(choices, "Leave the tavern with your sword");
    text =
        "You show your card and after waiting a few moments, the grizzled man "
        "grants\n"
        "you victory. You won the game!\n"
        "The man give you his old rusty sword.\n";
    img = get_image("level2.sword");
    if (player_ref != NULL) {
      player_ref->strength += 2;  // Increase the strength of the player
    }
  }

  int ch = 0;
  while (ch != '0') {
    ch = window_frame("The game ends", img, text, choices);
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
  if (player_choices != NULL) {
    char buffer[1024] = {0};
    snprintf(buffer, 1024, "Congratulations! You can validate with\nJDHACK{%s}",
             player_choices);
    window_msg(buffer);
    return 0;
  } else {
    return tavern_game();
  }
}

static int play_game(void) {
  const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
  const char *opponent_choices[] = {"discard his card to draw a new one",
                                    "wait a turn"};
  unsigned char player_choices[9];
  char text_buffer[1024] = {0};

  memset(player_choices, '0', sizeof(player_choices));

  snprintf(
      text_buffer, 1024,
      "Welcome to the High Card Wins game! Draw a card and try to have the \n"
      "highest card. You will play against the grizzled man. Good luck!\n\nYou "
      "drew a %s (Value: %d).\n",
      suits[d4() - 1], d6());

  Choices *choices = create_choices();
  choices_add(choices, "Discard you card to draw a new one");
  choices_add(choices, "Wait a turn");
  choices_add(choices, "End the game here");

  int turns = 5;
  int ch = 0;
  while (ch != '0' && ch != '1' && ch != '2' && turns > 0) {
    --turns;
    ch = window_frame("Tavern Challenge", get_image("level2.cards"),
                      text_buffer, choices);
    player_choices[turns] = ch;
    switch (ch) {
      case '0':
        snprintf(
            text_buffer, 1024,
            "You wonder for a while and decide to discard you card for a new "
            "one\n\n"
            "You drew a %s (Value: %d).\n\nThe grizzled man decided to %s...\n",
            suits[d4() - 1], d6(), opponent_choices[flip()]);
        ch = 0;  // Reset choices
        break;
      case '1':
        snprintf(text_buffer, 1024,
                 "You wonder for a while and decide to wait for the turn\n\n"
                 "The grizzled man decided to %s...\n",
                 opponent_choices[flip()]);
        ch = 0;  // Reset choices
        break;
      case '2':
        // Don't reset choices so we exit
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

  player_choices[5] = has_slept ? '1' : '0';
  player_choices[6] = has_explored_house ? '1' : '0';
  player_choices[7] = has_speaked_to_villagers ? '1' : '0';
  player_choices[8] = 0;
  char hash[RIPEMD160_DIGEST_SIZE];
  ripemd160(player_choices, sizeof(player_choices) - 1, hash);

  // fprintf(stderr, "Here are the choices: %s\n", player_choices);
  // hexdump(stderr, hash, RIPEMD160_DIGEST_SIZE);
  // Here are the choices: 02100101
  // 0000  e1 51 67 57 d5 87 9a 29 61 bf 5d fd 44 13 7e 75  |.QgW...)a.].D.~u|
  // 0010  ef 0f f5 fa                                      |....|
  if (memcmp(hash, solution, RIPEMD160_DIGEST_SIZE) == 0) {
    // Found the correct solution
    return game_outcome(player_choices);
  } else {
    // Invalid solution
    return game_outcome(NULL);
  }
}

static int explore_village(void) {
  if (!has_slept) {
    // Player has not slept yet
    char *text =
        "The darkness of the village looms around you, and the chilling howls "
        "in the\n"
        "distance send shivers down your spine. You feel a deep sense of dread "
        "as\n"
        "shadows dance in the corners of your vision. The thought of exploring "
        "this\n"
        "forsaken place at night fills you with fear.\n";
    Choices *choices = create_choices();
    choices_add(choices,
                "You decide it is best to find shelter and wait for the dawn.");

    int ch = 0;
    while (ch != '0') {
      ch = window_frame("It's dark outside", get_image("level2.village_night"),
                        text, choices);
      switch (ch) {
        case '0':
          // Return to the village visit to allow the player to sleep
          choices_dispose(choices);
          return visit_village();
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
  } else {
    // Player has slept, now exploring the village in the daylight
    char *text =
        "The village looks different in the daylight, though still shrouded in "
        "an air \n"
        "of neglect. You notice the remnants of what once might have been a "
        "bustling\n"
        "community. The streets are lined with abandoned houses, their "
        "windows\n"
        "shattered and doors hanging ajar. As you walk, you hear the faint "
        "sound of\n"
        "a stream nearby, and the smell of something cooking wafts through the "
        "air,\n"
        "drawing you toward a small gathering of villagers near a well.\n";

    Choices *choices = create_choices();
    choices_add(choices,
                "You approach the villagers to see if they can offer you "
                "any\ninformation or help.");
    choices_add(
        choices,
        "You decide to investigate the abandoned houses for any useful items.");

    int ch = 0;
    while (ch != '0' && ch != '1') {
      ch = window_frame("Exploring the Village",
                        get_image("level2.village_day"), text, choices);
      switch (ch) {
        case '0':
          choices_dispose(choices);
          return talk_to_villagers();  // Proceed to talk to the villagers
        case '1':
          // Investigate the abandoned houses is a dead end
          if (investigate_houses() == -1) {
            // Propagate the will to exit the game
            choices_dispose(choices);
            return -1;
          }
          ch = 0;  // Reset our choices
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
  }
  return 0;
}

static int sleep_in_stable(void) {
  char *text =
      "You settle down on the cold, hard floor of the stable, surrounded by "
      "the\n"
      "faint smell of hay. As you close your eyes, the sounds of the night "
      "seem to\n"
      "grow louder the rustling of leaves, the distant howls, and the "
      "occasional\n"
      "creak of the stable. Sleep comes slowly, but eventually, you drift off "
      "into\n"
      "a restless slumber.\n";

  Choices *choices = create_choices();
  choices_add(choices, "You lay down and immediately fall asleep.");

  int ch = 0;
  while (ch != '0') {
    ch = window_frame("Sleeping during the night", NULL, text, choices);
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
  has_slept = 1;  // Mark that the player has slept
  return morning_in_village();
}

static int investigate_houses(void) {
  if (!has_explored_house) {
    has_explored_house = 1;
  }
  char *text =
      "You cautiously approach one of the abandoned houses, its door creaking\n"
      "ominously as you push it open. Inside, the air is stale, and dust "
      "covers\n"
      "every surface. You can see remnants of furniture, but everything is in "
      "\n"
      "disarray. As you search through the debris, you find nothing of "
      "interest.\n"
      "It seems that whatever value these houses once held has long since "
      "been\n"
      "stripped away...\n";

  Choices *choices = create_choices();
  choices_add(choices,
              "You decide to leave the house and consider your next move.");

  int ch = 0;
  while (ch != '0') {
    ch = window_frame("Investigate the Houses", NULL, text, choices);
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

int talk_to_villagers(void) {
  if (!has_speaked_to_villagers) {
    has_speaked_to_villagers = 1;
  }
  char *text =
      "You approach the small gathering of villagers. They look at you with a "
      "mix\n"
      "of curiosity and suspicion. One of them, an elderly woman with a "
      "weathered\n"
      "face, steps forward. 'If you're looking for something of value, you "
      "might\n"
      "want to check the tavern. I heard whispers that someone there possesses "
      "a\n"
      "sword, a relic of great power.' she says.\n";
  Choices *choices = create_choices();
  choices_add(choices, "You decide to head to the tavern.");

  int ch = 0;
  while (ch != '0') {
    ch = window_frame("Talking to the villagers", NULL, text, choices);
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
  return tavern_game();  // Automatically direct the player to the tavern to
                         // seek the sword
}

EXPORT int enter_level(Player *player) {
#if 0
  play_audio(get_audio("level2.village"), -1);  // Play forever
#endif
  print_chapter();
  player_ref = player;
  return visit_village();
}

EXPORT int leave_level(void) {
#if 0
  stop_audio();
#endif
  return 0;
}
