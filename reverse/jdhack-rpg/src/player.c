#include "player.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "debug.h"
#include "random.h"

#ifdef DEBUG
// Assume there will be only one player at the time 
static Player *current_player = NULL;

Player *get_current_player(void) {
    return current_player;
}
#endif // !DEBUG 

Player *create_player(char *name) {
  Player *p = malloc(sizeof(*p));
  if (p != NULL) {
    strncpy(p->name, name, PLAYER_NAME_LENGTH);
    p->HP = d20() + d10();
    p->strength = d20();
    p->dexterity = d20();
    p->intellect = d20();
    p->charisma = d20();
    p->luck = d20();
    p->xp = 0;
  }
  #ifdef DEBUG 
  current_player = p;
  #endif // !DEBUG
  return p;
}

int player_is_alive(Player *player) { return player != NULL && player->HP > 0; }

int player_level(Player *player) {
  return player != NULL ? player->xp / 100 : 0;
}

int player_save(Player *player, const char *filename) {
  if (player == NULL) {
    return -1;
  }

  uint64_t magic = PLAYER_FILE_MAGIC;
  FILE *fp = fopen(filename, "wb");
  if (fp == NULL) {
    return -1;
  }

  // Write magic and player attribute to file
  fwrite(&magic, sizeof(magic), 1, fp);
  fwrite(&player->name, PLAYER_NAME_LENGTH, 1, fp);
  fwrite(&player->HP, sizeof(player->HP), 1, fp);
  fwrite(&player->strength, sizeof(player->strength), 1, fp);
  fwrite(&player->dexterity, sizeof(player->dexterity), 1, fp);
  fwrite(&player->intellect, sizeof(player->intellect), 1, fp);
  fwrite(&player->charisma, sizeof(player->charisma), 1, fp);
  fwrite(&player->luck, sizeof(player->luck), 1, fp);
  fwrite(&player->xp, sizeof(player->xp), 1, fp);
  fclose(fp);
  return 0;
}

Player *player_load(const char *filename) {
  uint64_t magic;
  Player *player = malloc(sizeof(*player));
  if (player == NULL) {
    return NULL;
  }

  // Open the file for reading
  FILE *fp = fopen(filename, "rb");
  if (fp == NULL) {
    free(player);
    return NULL;
  }

  // Read the player stats from the file
  if ((fread(&magic, 1, sizeof(magic), fp) != sizeof(magic)) ||
      (magic != PLAYER_FILE_MAGIC) ||
      (fread(player->name, 1, PLAYER_NAME_LENGTH, fp) != PLAYER_NAME_LENGTH) ||
      (fread(&player->HP, 1, sizeof(player->HP), fp) != sizeof(player->HP)) ||
      (fread(&player->strength, 1, sizeof(player->strength), fp) !=
       sizeof(player->strength)) ||
      (fread(&player->dexterity, 1, sizeof(player->dexterity), fp) !=
       sizeof(player->dexterity)) ||
      (fread(&player->intellect, 1, sizeof(player->intellect), fp) !=
       sizeof(player->intellect)) ||
      (fread(&player->charisma, 1, sizeof(player->charisma), fp) !=
       sizeof(player->charisma)) ||
      (fread(&player->luck, 1, sizeof(player->luck), fp) !=
       sizeof(player->luck)) ||
      (fread(&player->xp, 1, sizeof(player->xp), fp) != sizeof(player->xp))) {
    free(player);
    fclose(fp);
    return NULL;
  }
  fclose(fp);
  #ifdef DEBUG 
  current_player = player;
  #endif // !DEBUG
  return player;
}

void player_dispose(Player *p) {
  if (p != NULL) {
    #ifdef DEBUG 
    current_player = NULL;
    #endif // !DEBUG
    free(p);
  }
}
