#ifndef ENEMY__HH
#define ENEMY__HH

#include <string>

class Enemy {
public:
  Enemy(unsigned short HP, unsigned short attack, unsigned short defense, std::string description, const char *img_path) 
    : HP(HP), attack(attack), defense(defense), description(description), img_path(img_path) 
  {};

  std::string getDescription() {
    return description;
  }
  unsigned short getHP() {
    return HP;
  }
  void setHP(unsigned short HP) {
    this->HP = HP; 
  }
  unsigned short getAttack() {
    return attack;
  }
  unsigned short getDefense() {
    return defense;
  }
  const char *getImage() {
    return img_path;
  }

private:
  unsigned short HP;
  unsigned short attack;
  unsigned short defense;
  std::string description;
  const char *img_path;
};

Enemy randomEnemy();

#endif // !ENEMY__HH
