#pragma once

#include <string>

#include "Component.h"
#include "Sprite.h"


class Zombie : public Component {
public:
    Zombie(GameObject& associated);
    
    void Damage(int damage);

    void Update(float dt);
    void Render();

private:
    int hitpoints;
};