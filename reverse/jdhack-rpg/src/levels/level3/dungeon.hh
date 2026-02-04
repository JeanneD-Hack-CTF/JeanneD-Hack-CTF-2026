#ifndef DUNGEON__HH
#define DUNGEON__HH

#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "room.hh"
#include "flag.hh"
#include "player.h"

#define ROOM_SIZE     (5)

class Dungeon {
 public:
  // Dungeon(unsigned int seed, unsigned int width, unsigned int height,
  //         unsigned int critical_path, unsigned int branches,
  //         unsigned int branch_length);

  Dungeon(unsigned int seed);
  int explore(Player *player);

#if 0
  void display(std::ostringstream &stream) const {
    for (int y = 0; y < height; ++y) {
      for (int row = 0; row < ROOM_SIZE; ++row) {
        for (int x = 0; x < width; ++x) {
          if (grid[y][x]) {
            if (row == 0) {  // Top
              stream << " ###" << ((grid[y][x]->hasDoor(NORTH)) ? " " : "#")
                     << "###";
            } else if (row == (ROOM_SIZE - 1)) {  // Bottom
              stream << " ###" << ((grid[y][x]->hasDoor(SOUTH)) ? " " : "#")
                     << "###";
            } else if (row == ROOM_SIZE / 2) {
              stream << " " << ((grid[y][x]->hasDoor(WEST)) ? " " : "#")
                     << "  "
                     << grid[y][x]->getRoomTypeToString()
                     << "  "
                     // << x << "," << y << " "
                     << ((grid[y][x]->hasDoor(EAST)) ? " "
                                                     : "#");  // Center letter
            } else {
              stream << " #     #";  // Empty space
            }
          } else {
            stream << "        ";  // Empty space for no room
          }
        }
        stream << std::endl;  // New line after each row of rooms
      }
    }
    stream << "Current room: " << currentRoom->getX() << ", " << currentRoom->getY() << std::endl;
    stream << "Hidden room: " << finalRoom->getX() << ", " << finalRoom->getY() << std::endl;
  }
#endif

 private:
  unsigned int width;
  unsigned int height;
  unsigned int critical_path;
  unsigned int branches;
  unsigned int branch_length;
  std::vector<std::vector<std::shared_ptr<Room>>> grid;
  std::shared_ptr<Room> currentRoom;
  std::shared_ptr<Room> finalRoom;
  std::vector<std::shared_ptr<Room>> branch_candidates;

  void generateDungeon();
  void generateBranches();
  bool generatePath(int startX, int startY, unsigned int length,
                    unsigned short type);
  void connectRooms();
  void fillDungeon();
  void hideSecretRoom();

  void moveTo(int facing);
  int randomEncounter(Player *player);
  int searchRoom(Player *player);
  int checkHiddenRoom(Player *player); 
};

#endif // !DUNGEON__HH
