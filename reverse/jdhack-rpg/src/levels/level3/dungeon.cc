#include "dungeon.hh"

#include <math.h>
#include <ctype.h>

#include "enemy.hh"
#include "random.h"
#include "ressources.h"
#include "window.h"

// Helper function
std::string randomElement(const std::vector<std::string> &elements) {
  return elements[std::rand() % elements.size()];
}

int distance(unsigned short x1, unsigned short y1, unsigned short x2,
             unsigned short y2) {
  return (int)(0.5 + sqrt(pow(x1 - x2, 2) + pow(y1 - y2, 2)));
}

// Dungeon::Dungeon(unsigned int seed, unsigned int width, unsigned int height,
//     unsigned int critical_path, unsigned int branches,
//     unsigned int branch_length)
//   : width(width),
//   height(height),
//   critical_path(critical_path),
//   branches(branches),
//   branch_length(branch_length) {
//
//  Use hardcoded values as they are not really usefull for the player and
//  I feel like it add difficulty for nothing
Dungeon::Dungeon(unsigned int seed)
    : width(10), height(10), critical_path(13), branches(3), branch_length(3) {
  // Initialize random seed
  std::srand(seed);

  // Create a grid of rooms
  grid.resize(height, std::vector<std::shared_ptr<Room>>(width, nullptr));
  generateDungeon();
}

int Dungeon::explore(Player *player) {
  // Compute initial player direction (should at least have one)
  unsigned short facing = 0;
  for (int dir = 0; dir < 4; ++dir) {
    if (currentRoom->hasDoor(dir)) {
      facing = dir;
    }
  }

  // The more entropy, the more likely an encounter will trigger
  unsigned short entropy = d4();
  // Player start from the currentRoom
  while (player_is_alive(player)) {
    // Store the choices in C++ vector so string don't get GC
    std::vector<std::tuple<std::string, int>> vec_choices;
    unsigned short dynamic_choices_count = 0;
    // Forge the name of the frame to draw
    std::string img = "level3.wall_xxx";
    // Generate "dynamic" choices
    Choices *choices = create_choices();
    for (int dir = 0; dir < 4; ++dir) {
      unsigned short idx = DIRECTION_MAP[facing][dir];
      if (currentRoom->hasDoor(dir)) {
        // Add the choice to the list
        vec_choices.push_back(std::make_tuple(MOVEMENT_STRINGS[idx], dir));
        choices_add(choices, MOVEMENT_STRINGS[idx].c_str());
        switch (idx) {
          case 0:
            img[13] = tolower(MOVEMENT_STRINGS[idx][0]);
            break;
          case 1:
            img[14] = tolower(MOVEMENT_STRINGS[idx][0]);
            break;
          case 3:
            img[12] = tolower(MOVEMENT_STRINGS[idx][0]);
            break;
          default:
            break;
        }
        ++dynamic_choices_count;
      }
    }
    // Add "static" choices
    choices_add(choices, "Search the room for loot");

    std::stringstream ss;
    ss << "Coordinate: (" << currentRoom->getX() << ", "
       << currentRoom->getY() << ")" << std::endl;
    ss << "Facing: " << DIRECTION_STRINGS[facing] << std::endl << std::endl;
    ss << currentRoom->getDescription();
    std::string description = ss.str();

    // Tweak here to increase/decrease the encounter chance
    if (!currentRoom->isVisited() && (d20()) <= entropy) {
      // Generate a random encounter
      int ch = randomEncounter(player);
      if (IS_EXIT_KEY(ch)) {
        return 0;
      }
      if (ch < 0) {  // Player likely died, return the error
        return ch;
      }
      // Reset entropy & Update room
      entropy = d4();
      currentRoom->setVisited(true);
    } else {
      entropy += d4();
      int ch = window_frame("Dungeon", get_image(img.c_str()),
                            description.c_str(), choices);

      currentRoom->setVisited(true);  // Update currentRoom before potentially
                                      // moving to the next one
      if (IS_EXIT_KEY(ch)) {
        return 0;
      } else if ('0' <= ch && ch < '9') {
        if ((ch - '0') < list_length(choices) &&
            (ch - '0') < dynamic_choices_count) {  // Dynamic choices
          // Update facing direction
          facing = std::get<1>(vec_choices[ch - '0']);
          moveTo(facing);
        } else {  // Static choices
          ch = (ch - '0') - dynamic_choices_count;
          switch (ch) {
            case 0:
              ch = searchRoom(player);
              break;
            case 3:  // Hidden choice
              ch = checkHiddenRoom(player);
              break;
            default:
              break;
          }
          if (IS_EXIT_KEY(ch)) {
            return 0;
          }
        }
      } else {
        window_msg("I did not understand what you are saying");
      }
    }
    choices_dispose(choices);
  }
  return 0;
}

void Dungeon::generateDungeon() {
  // Place the entrance more or less at the center
  int startX = (width / 2) + (std::rand() % (width / 4));
  int startY = (height / 2) + (std::rand() % (height / 4));
  grid[startY][startX] = std::make_shared<Room>(startX, startY, STARTING_ROOM);
  currentRoom = grid[startY][startX];
  currentRoom->setVisited(true);  // No encounter in the first room

  // Generate the critical_path
  while (!this->generatePath(startX, startY, critical_path, REGULAR_ROOM)) {
    // Need to reset the vector
    branch_candidates.clear();
  }
  // Generate the branches
  this->generateBranches();
  // Connect rooms
  this->connectRooms();
  // Hide secreet room
  this->hideSecretRoom();
  // Fill the rooms with ambiance & monsters
  this->fillDungeon();
}

void Dungeon::generateBranches() {
  unsigned int created = 0;
  int x = 0;
  int y = 0;
  while (created < branches && branch_candidates.size() > 0) {
    unsigned int idx = std::rand() % branch_candidates.size();
    std::shared_ptr<Room> candidate = branch_candidates[idx];
    if (this->generatePath(candidate->getX(), candidate->getY(), branch_length,
                           BRANCH_ROOM)) {
      created++;
    } else {
      // Remove candidate
      branch_candidates.erase(branch_candidates.begin() + idx);
    }
  }
}

bool Dungeon::generatePath(int startX, int startY, unsigned int length,
                           unsigned short type) {
  if (length == 0) {
    return true;  // Reach the end of the generation
  }

  int x = 0;
  int y = 0;
  // Randomly move in one of the four directions
  int direction = std::rand() % 4;
  switch (direction) {
    case NORTH:
      y--;
      break;  // Move up
    case SOUTH:
      y++;
      break;  // Move down
    case EAST:
      x--;
      break;  // Move left
    case WEST:
      x++;
      break;  // Move right
  }

  // Iterate over the 4 directions, starting with the randomly selected one
  for (int i = 0; i < 4; ++i) {
    // Check that the next position is valid and there is not already a room
    if ((startX + x >= 0 && startX + x < width) &&
        (startY + y >= 0 && startY + y < height) &&
        (grid[startY + y][startX + x] == nullptr)) {
      grid[startY + y][startX + x] =
          std::make_shared<Room>(startX + x, startY + y, type);
      if (this->generatePath(startX + x, startY + y, length - 1, type)) {
        if (length > 1) {
          branch_candidates.push_back(grid[startY + y][startX + x]);
        } else if (finalRoom == nullptr) {
          // Update finalRoom
          finalRoom = grid[startY + y][startX + x];
          finalRoom->setRoomType(SECRET_ROOM);
        }
        return true;  // Propagate
      } else {
        // Generate fail, remove our changes
        grid[startY + y][startX + x] = nullptr;
      }
    }
    x = 0;
    y = 0;
    switch (direction) {
      case NORTH:
        x++;
        break;  // Moved up, now right
      case SOUTH:
        x--;
        break;  // Moved down, now left
      case EAST:
        y--;
        break;  // Moved left, now up
      case WEST:
        y++;
        break;  // Moved right, now down
    }
  }

  return false;  // Fail to generate the path, backtrack
}

void Dungeon::connectRooms() {
  for (int y = 0; y < height; ++y) {
    for (int x = 0; x < width; ++x) {
      if (grid[y][x]) {
        // Check and connect to the room above
        if ((y > 0 && grid[y - 1][x])) {
          grid[y][x]->addDoor(NORTH);
          grid[y - 1][x]->addDoor(SOUTH);
        }
        // Check and connect to the room below
        if ((y < height - 1 && grid[y + 1][x])) {
          grid[y][x]->addDoor(SOUTH);
          grid[y + 1][x]->addDoor(NORTH);
        }
        // Check and connect to the room to the left
        if ((x > 0 && grid[y][x - 1])) {
          grid[y][x]->addDoor(WEST);
          grid[y][x - 1]->addDoor(EAST);
        }
        // Check and connect to the room to the right
        if ((x < width - 1 && grid[y][x + 1])) {
          grid[y][x]->addDoor(EAST);
          grid[y][x + 1]->addDoor(WEST);
        }
      }
    }
  }
}

void Dungeon::fillDungeon() {
  std::vector<std::string> adjectives = {
      "dark",   "damp",   "eerie",    "ancient",    "mysterious",
      "gloomy", "silent", "haunting", "flickering", "shadowy"};
  std::vector<std::string> nouns = {"chamber", "hall", "passage",
                                    "tunnel",  "room", "corridor"};

  std::vector<std::string> atmosphericDetails = {
      "The air is thick with the scent of damp earth.",
      "Faint sounds of dripping water can be heard in the distance.",
      "A chill runs down your spine as you step further inside.",
      "The walls are covered in strange markings that seem to shift in the "
      "shadows.",
      "You can feel a presence watching you from the darkness."};
  // List of possible items or events
  std::vector<std::string> items = {
      "a rusty sword. It instantly broke as you take it",
      "nothing",
      "an empty chest.",
      "a mysterious scroll, you cannot read it.",
      "nothing but dust.",
      "a few gold coins.",
      "nothing."};
  // Fill ambiance and monster for normal rooms
  for (int y = 0; y < height; ++y) {
    for (int x = 0; x < width; ++x) {
      if (grid[y][x]) {
        unsigned short type = grid[y][x]->getRoomType();
        if (type == REGULAR_ROOM || type == BRANCH_ROOM ||
            type == STARTING_ROOM) {
          // Randomly select elements from the lists
          std::string ambiance;
          ambiance += "You enter a " + randomElement(adjectives) + " " +
                      randomElement(nouns) + ".\n\n";
          ambiance += randomElement(atmosphericDetails) + " ";
          grid[y][x]->setDescription(ambiance);

          // Set the loot
          std::string foundItem = "You found " + randomElement(items);
          grid[y][x]->setLoot(foundItem);
        }
      }
    }
  }
}

void Dungeon::hideSecretRoom() {
  // Hide the secret room
  int x = finalRoom->getX();
  int y = finalRoom->getY();
  finalRoom->setVisited(true);  // No encounter possible
  if (grid[y][x]) {
    // Check and remove to the room above
    if ((y > 0 && grid[y - 1][x])) {
      grid[y][x]->removeDoor(NORTH);
      grid[y - 1][x]->removeDoor(SOUTH);
    }
    // Check and remove to the room below
    if ((y < height - 1 && grid[y + 1][x])) {
      grid[y][x]->removeDoor(SOUTH);
      grid[y + 1][x]->removeDoor(NORTH);
    }
    // Check and remove to the room to the left
    if ((x > 0 && grid[y][x - 1])) {
      grid[y][x]->removeDoor(WEST);
      grid[y][x - 1]->removeDoor(EAST);
    }
    // Check and remov to the room to the right
    if ((x < width - 1 && grid[y][x + 1])) {
      grid[y][x]->removeDoor(EAST);
      grid[y][x + 1]->removeDoor(WEST);
    }
  }
}

int Dungeon::randomEncounter(Player *player) {
  Enemy enemy = randomEnemy();
  window_msg(("While walking inside the dungeon you encounter a " +
              enemy.getDescription())
                 .c_str());

  while (player_is_alive(player) && enemy.getHP() > 0) {
    // Display enemy image and combat description
    Image *enemyImage = get_image(enemy.getImage());
    char *text = new char[256];  // Adjust size as needed
    snprintf(
        text, 256,
        "You encounter %s!\n\nYour HP: %d\t\tEnemy HP: %d\nWhat will you do?",
        enemy.getDescription().c_str(), player->HP, enemy.getHP());

    Choices *choices = create_choices();
    choices_add(choices, "Attack with Strength");
    choices_add(choices, "Attack with Magic");
    choices_add(choices, "Try to escape");

    int ch = 0;
    while (ch != '0' && ch != '1' && ch != '2') {
      ch = window_frame("Combat", enemyImage, text, choices);
      switch (ch) {
        case '0':  // Attack with Strength
        {
          int playerDamage = player->strength - enemy.getDefense();
          if (playerDamage < 0) playerDamage = 0;  // No negative damage
          if (enemy.getHP() < playerDamage)
            playerDamage = enemy.getHP();  // No negative HP
          enemy.setHP(enemy.getHP() - playerDamage);
          window_msg((player->name + std::string(" attacks ") +
                      enemy.getDescription() + " for " +
                      std::to_string(playerDamage) + " damage!")
                         .c_str());
        } break;
        case '1':  // Attack with Magic
        {
          int magicDamage =
              player->intellect -
              enemy.getDefense();  // Assuming magic uses intellect
          if (magicDamage < 0) magicDamage = 0;  // No negative damage
          if (enemy.getHP() < magicDamage)
            magicDamage = enemy.getHP();  // No negative HP
          enemy.setHP(enemy.getHP() - magicDamage);
          window_msg((player->name + std::string(" casts a spell on ") +
                      enemy.getDescription() + " for " +
                      std::to_string(magicDamage) + " damage!")
                         .c_str());
        } break;
        case '2':
          window_msg(
              "Come on! Real hero don't run away when there is a danger");
          break;
        default:
          // User request exits
          if (IS_EXIT_KEY(ch)) {
            choices_dispose(choices);
            delete[] text;
            return ch;
          } else {
            window_msg("I did not understand what you are saying");
          }
      }
    }

    // Check if enemy is defeated
    if (enemy.getHP() <= 0) {
      window_msg((enemy.getDescription() + " has been defeated!").c_str());
      player->xp += 50;  // Some XP is gained
      delete[] text;
      choices_dispose(choices);
      return 0;
    }

    // Enemy's turn to attack
   int enemyDamage =
        (enemy.getAttack() + d4()) - (player->luck / 2);
    if (enemyDamage < 0) enemyDamage = 0;  // No negative damage
    if (player->HP < enemyDamage) enemyDamage = player->HP;  // No negative HP
    player->HP -= enemyDamage;
    window_msg((enemy.getDescription() + " attacks " + player->name + " for " +
                std::to_string(enemyDamage) + " damage!")
                   .c_str());

    // Check if player is defeated
    if (!player_is_alive(player)) {
      window_msg((std::string(player->name) + " has been defeated!").c_str());
      delete[] text;
      choices_dispose(choices);
      return -1;
    }
  }
  return 0;
}

int Dungeon::searchRoom(Player *player) {
  std::string loot = currentRoom->getLoot();
  if (!loot.empty()) {
    window_msg(loot.c_str());
    loot = "";
    currentRoom->setLoot(loot);
  } else {
    window_msg("There is nothing in this room");
  }
  return 0;
}

int Dungeon::checkHiddenRoom(Player *player) {
  // TODO: maybe add some anti debug ???
  if (distance(currentRoom->getX(), currentRoom->getY(), finalRoom->getX(),
               finalRoom->getY()) == 1) {
    // Set the loot
    char buffer[1024];
    get_flag(buffer);
    std::string loot = "You found " + std::string(buffer);
    currentRoom->setLoot(loot);
    currentRoom->setDescription("What a weird room! You wonder how you ended up here!");
    // Create our choices 
    Choices *choices = create_choices();
    choices_add(choices, "Search the room for loot");
    while (1) {
    int ch = window_frame("Weird Room", get_image("level3.wall_xxx"),
                          currentRoom->getDescription().c_str(), choices);
      if (IS_EXIT_KEY(ch)) {
        choices_dispose(choices);
        return 'q';
      } else if ('0' == ch) { 
        searchRoom(player);
        choices_dispose(choices);
        window_msg("You feel the floor crackling...\nYou suddently fall into the darkness...\n"); 
        return 'q';  // Exit
      } else {
        window_msg("I did not understand what you are saying");
      }
    }
  }
  return 0;
}

void Dungeon::moveTo(int facing) {
  int y = currentRoom->getY();
  int x = currentRoom->getX();
  // Update the next room
  if (facing == NORTH) {
    currentRoom = grid[y - 1][x];
  } else if (facing == EAST) {
    currentRoom = grid[y][x + 1];
  } else if (facing == SOUTH) {
    currentRoom = grid[y + 1][x];
  } else if (facing == WEST) {
    currentRoom = grid[y][x - 1];
  }
}
