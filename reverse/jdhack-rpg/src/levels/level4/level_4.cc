#include <cstring>

#include "player.h"
#include "ressources.h"
#include "window.h"

#include "bytecode.tab.h"
#include "wyrm_vm.hh"

#include "chall.h"

extern int yyparse(void);
extern FILE *yyin;
extern WyrmVM vm;

static void print_chapter(void) {
  Image *r1 = get_image("level4.chapter_four");
  Image *r2 = get_image("level4.here_be_dragon");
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

static void credits(void) {
  Image *r = get_image("credits");
  window_clear();
  fadein_image(r);
  window_getch();
  fadeout_image(r);
}

static int player_cmp(Player *player) {
  short *ptr = (short *)(((unsigned char *)player) + 22);
  char stats[] = "JDHACK";
  for (int i = 0; i < 6; ++i) {
    if ((char)ptr[i] != stats[i]) {
      return 1;
    }
  }
  return 0;
}

static int use_thuum(void) {
  FILE *fp = fmemopen((void *)chall_bytecode.c_str(), chall_bytecode.length(), "r");
  if (fp == NULL) {
    return 1;
  }
  try {
    vm.reset();

    yyin = fp;    // Set the input for the lexer
    yyparse();    // Start parsing
    fclose(fp);   // Close the file

    vm.execute();
#if DEBUG
    if (vm.isRunning()) {
      std::cerr << "VM was not halted properly";
    }
    std::cerr << vm.toString();
#else 
    if (vm.isRunning()) {
      return 1;
    }
#endif
    return vm.top();
  } catch (std::runtime_error& error) {
#if DEBUG
    std::cerr << "VM encounter an exception: " << error.what();
#endif
  }
  return 1; 
}

static int dragon_fight_fail(Player *player, const char* attempt) {
  std::string text;
  
  if (strcmp(attempt, "heart") == 0) {
    text = "Your weapon barely scratches its armored scales.\n";
  } else if (strcmp(attempt, "eyes") == 0) {
    text = "The dragon pulls back too quickly. You miss.\n";
  } else if (strcmp(attempt, "weakness") == 0) {
    text = "You find no weakness. The beast is too powerful.\n";
  } else {
    text = "Your hesitation costs you.\n";
  }
  
  text += "\nThe dragon unleashes a torrent of flames.\n"
          "You are consumed by dragonfire.\n\n";

  window_msg(text.c_str());
  game_over();
  return -1; // Game over
}

static int dragon_shout_victory(Player *player) {
  window_msg("You feel ancient power stirring within you.\n"
            "You speak in the dragon tongue:\n\n"
            "'FUS RO DAH!'\n\n"
            "The dragon is blasted against the cavern wall.\n\n"
            "'I am... defeated... by my own kind...'\n\n"
            "The great beast collapses. Victory is yours!");
  credits();
  return 0; // Victory!
}

static int fight_dragon(Player *player) {
  std::string text =
      "The dragon rises to its full height, towering above you.\n"
      "Its claws are like swords, its teeth like spears.\n"
      "This may be your final battle.\n";

  Choices *choices = create_choices();
  choices_add(choices, "Strike at its heart.");
  choices_add(choices, "Aim for its eyes.");
  choices_add(choices, "Look for a weakness.");
  
  // Hidden choice appears here too
  if (player_cmp(player) == 0) {
    choices_add(choices, "Use the Thu'um - the Voice.");
  }

  int ch = window_frame("Dragon Battle",
                        get_image("level4.dragon_fire"), text.c_str(),
                        choices);
  
  choices_dispose(choices);
  
  switch (ch) {
    case '0':
      return dragon_fight_fail(player, "heart");
    case '1':
      return dragon_fight_fail(player, "eyes");
    case '2':
      return dragon_fight_fail(player, "weakness");
    case '3':
      if (player_cmp(player) == 0 && use_thuum() == 0) {
        return dragon_shout_victory(player);
      }
      return dragon_fight_fail(player, "confused");
    default:
      if (IS_EXIT_KEY(ch)) {
        return -1;
      }
      return dragon_fight_fail(player, "hesitation");
  }
}

static int sneak_past_dragon(Player *player) {
  window_msg("You step carefully around the beast, but kick a loose stone.\n"
            "The dragon's eyes snap open like burning coals!\n"
            "'WHO DARES DISTURB MY SLUMBER?'");
  return fight_dragon(player);
}

static int explore_deep_cave(Player *player) {
  std::string text =
      "You venture deeper into the cave system. The air grows warmer\n"
      "with each step, and a faint red glow appears ahead.\n\n"
      "As you round a corner, the tunnel opens into a massive cavern.\n"
      "Your heart stops. In the center lies an enormous dragon,\n"
      "its golden scales reflecting the dim light.\n";

  Choices *choices = create_choices();
  choices_add(choices, "Try to sneak past quietly.");
  choices_add(choices, "Attack while it's sleeping.");
  choices_add(choices, "Back away slowly.");
  
  // // Hidden choice only appears if player_cmp returns 0
  // if (player_cmp(player) == 0) {
  //   choices_add(choices, "Speak in the ancient tongue.");
  // }

  int ch = 0;
  while (ch != '0' && ch != '1' && ch != '2' && ch != '3') {
    ch = window_frame("The Dragon's Lair",
                      get_image("level4.dragon"), text.c_str(),
                      choices);
    switch (ch) {
      case '0':
        choices_dispose(choices);
        return sneak_past_dragon(player);
      case '1':
        choices_dispose(choices);
        return fight_dragon(player);
      case '2':
        window_msg("You back away, but there's nowhere to go.\n"
                  "The dragon stirs. You must face it.");
        ch = 0;  // reset choice
        break;
      // case '3':
      //   if (player_cmp(player) == 0) {
      //     choices_dispose(choices);
      //     return dragon_shout_victory(player);
      //   }
      //   // fallthrough to default if hidden choice shouldn't be available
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


static int wake_up_in_cave(Player *player) {
  std::string text =
      "You slowly regain consciousness, your head throbbing with pain.\n"
      "The fall knocked you out cold. As your vision clears, you realize\n"
      "you're lying on cold stone in a dimly lit cavern.\n\n"
      "Strange glowing crystals provide just enough light to see.\n"
      "You can hear the distant sound of dripping water echoing\n"
      "through the tunnels ahead.\n";

  Choices *choices = create_choices();
  choices_add(choices, "Check yourself for injuries.");
  choices_add(choices, "Look around the cavern more carefully.");
  choices_add(choices, "Head deeper into the cave system.");

  int ch = 0;
  while (ch != '0' && ch != '1' && ch != '2') {
    ch = window_frame("Awakening in the Depths",
                      get_image("cave_awakening"), text.c_str(),
                      choices);
    switch (ch) {
      case '0':
        window_msg("You're bruised but nothing seems broken.\n"
                  "You can continue your journey.");
        ch = 0;  // reset choice
        break;
      case '1':
        window_msg("The cavern walls are covered in ancient markings.\n"
                  "This place is very old... and something feels wrong.");
        ch = 0;  // reset choice
        break;
      case '2':
        choices_dispose(choices);
        return explore_deep_cave(player);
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
  // hexdump(stderr, ((unsigned char *)player) + 22, sizeof(Player) - 22);
  // fprintf(stderr, "player_cmp: %d\n", player_cmp(player));
  print_chapter();
  return wake_up_in_cave(player); //rest_in_village(player);
}

extern "C" EXPORT int leave_level(void) {
  return 0;
}
