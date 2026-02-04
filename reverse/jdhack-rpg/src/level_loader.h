#ifndef LEVEL_LOADER__H
#define LEVEL_LOADER__H

#ifdef __cplusplus
extern "C" {
#endif

#include "list.h"
#include "player.h"

LinkedList *list_levels(const char *directory);

int run_level(const char *level, Player *player);

void levels_dispose(LinkedList *levels);

#ifdef __cplusplus
}
#endif

#endif  // !LEVEL_LOADER__H
