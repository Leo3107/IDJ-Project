#include "Character.h"

Character::Character(GameObject& associated, std::string sprite) : Component(associated) {
    linearSpeed = 100;
    speed = Vec2(0, 0);
    hp = 100;
    deathTimer.Restart();
}