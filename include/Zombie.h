#pragma once

#include "Component.h"
#include "Sound.h"

class Zombie : public Component {
public:
    Zombie(GameObject& associated);

    void Damage(int damage);

    void Update(float dt) override;
    void Render() override;

private:
    int hitpoints;
    Sound deathSound;
};
