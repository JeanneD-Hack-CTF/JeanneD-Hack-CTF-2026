
#include "room.hh"

Room::Room(unsigned int x, unsigned int y, unsigned short type)
    : x(x),
      y(y),
      description(""),
      loot(""),
      type(type),
      doors(0),
      visited(false) {}

unsigned int Room::getX() { return x; }

unsigned int Room::getY() { return y; }

void Room::setDescription(const std::string &desc) { description = desc; }

std::string Room::getDescription() const { return description; }

unsigned short Room::getRoomType() const { return type; }

std::string Room::getRoomTypeToString() const {
  switch (type) {
    case STARTING_ROOM:
      return "S";
    case REGULAR_ROOM:
      return "R";
    case BRANCH_ROOM:
      return "B";
    case SECRET_ROOM:
      return "F";
    default:
      return "?";
  }
}

void Room::setRoomType(unsigned short type) { this->type = type; }

void Room::addDoor(unsigned short direction) { doors |= (1 << direction); }

void Room::removeDoor(unsigned short direction) { doors &= ~(1 << direction); }

bool Room::hasDoor(unsigned short direction) const {
  return doors & (1 << direction);
}

bool Room::isVisited() const { return visited; }

void Room::setVisited(bool visited) { this->visited = visited; }

std::string Room::getLoot() { return loot; }

void Room::setLoot(std::string &loot) { this->loot = loot; }
