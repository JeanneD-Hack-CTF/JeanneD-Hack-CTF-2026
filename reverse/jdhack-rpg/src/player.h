#ifndef PLAYER__H
#define PLAYER__H

#ifdef __cplusplus
extern "C" {
#endif

#include "api.h"

#define PLAYER_NAME_LENGTH 20
// Magic is b'JDHACKPL'.hex()
#define PLAYER_FILE_MAGIC 0x4c504b434148444a
#define PLAYER_SAVE_FILE "player.save"

typedef struct Player {
  // Name
  char name[PLAYER_NAME_LENGTH + 1];
  // Player characteristic
  short HP;
  short strength;
  short dexterity;
  short intellect;
  short charisma;
  short luck;
  unsigned int xp;
} Player;

#ifdef DEBUG
Player *get_current_player(void);
#endif // DEBUG

// Creates a new player instance with the specified name.
API Player *create_player(char *name);
// Checks if the specified player is alive.
API int player_is_alive(Player *player);
// Return player current level
API int player_level(Player *player);
// Saves the state of the specified player to a file.
API int player_save(Player *player, const char *filename);
// Loads a player's state from a specified file.
API Player *player_load(const char *filename);
// Frees the memory allocated for the specified player.
API void player_dispose(Player *p);

#ifdef __cplusplus
}
#endif

#endif  // !PLAYER__H
