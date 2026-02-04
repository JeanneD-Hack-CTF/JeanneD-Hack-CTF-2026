#ifndef ROOM__HH
#define ROOM__HH

#include <string>

#define NORTH (0)
#define EAST (1)
#define SOUTH (2)
#define WEST (3)

#define ROOM_SIZE (5)

#define STARTING_ROOM (1)
#define REGULAR_ROOM (2)
#define BRANCH_ROOM (3)
#define SECRET_ROOM (0xff)

static std::string DIRECTION_STRINGS[] = {"North", "East", "South", "West"};
static std::string MOVEMENT_STRINGS[] = {"Forward", "Right", "Backward",
                                         "Left"};
// Hold a list of indexes to movement_strings array so we can do
// MOVEMENT_STRINGS[DIRECTION_MAP[FACING][DIRECTION]];
static unsigned short DIRECTION_MAP[4][4] = {{/* NORTH */
                                              NORTH, EAST, SOUTH, WEST},
                                             {
                                                 /* EAST */
                                                 WEST,
                                                 NORTH,
                                                 EAST,
                                                 SOUTH,
                                             },
                                             {
                                                 /* SOUTH */
                                                 SOUTH,
                                                 WEST,
                                                 NORTH,
                                                 EAST,
                                             },
                                             {/* WEST */
                                              EAST, SOUTH, WEST, NORTH}};

class Room {
 public:
  Room(unsigned int x, unsigned int y, unsigned short type);
  unsigned int getX();
  unsigned int getY();
  void setDescription(const std::string &desc);
  std::string getDescription() const;
  unsigned short getRoomType() const;
  std::string getRoomTypeToString() const;
  void setRoomType(unsigned short type);
  void addDoor(unsigned short direction);
  void removeDoor(unsigned short direction);
  bool hasDoor(unsigned short direction) const;
  bool isVisited() const;
  void setVisited(bool visited);
  std::string getLoot();
  void setLoot(std::string &loot);
 private:
  bool visited;
  unsigned int x;
  unsigned int y;
  unsigned short doors;
  unsigned short type;
  std::string description;
  std::string loot;
};

#endif // !ROOM__HH
