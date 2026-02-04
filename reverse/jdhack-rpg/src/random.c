#include "random.h"

#include <stdlib.h>

short d20(void) { return random() % 20 + 1; }

short d10(void) { return random() % 10 + 1; }

short d6(void) { return random() % 6 + 1; }

short d4(void) { return random() % 4 + 1; }

short flip(void) { return random() % 2; }
