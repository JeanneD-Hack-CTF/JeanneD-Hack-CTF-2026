#include "enemy.hh"

#include "random.h"

Enemy randomEnemy() {
  int type = d4();
  switch (type) {
    case 1:  // Goblin
      return Enemy(5 + d4(), 5 + d4(), 5 + d4(), "Weak Goblin",
                   "level3.goblin");

    case 2:  // Goblin
      return Enemy(10 + d4(), 10 + d4(), 10 + d4(), "Strong Goblin",
                   "level3.goblin");

    case 3:  // Skeleton
      return Enemy(10 + d10(), 10 + d4(), 10 + d4(), "Skeleton",
                   "level3.skeleton");

    case 4:  // Orc
      return Enemy(10 + d20(), 10 + d20(), 10 + d10(), "Fierce Orc",
                   "level3.orc");

    default:  // Rick Asley (should never happens but will appear in the
              // reverse)
      return Enemy(0xffff, 0xffff, 0xffff, "You know what's gonna happen...",
                   "rick");
  }
}
