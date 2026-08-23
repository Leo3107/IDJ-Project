#pragma once

#include "Component.h"
#include "Sound.h"
#include "Timer.h"

class Zombie : public Component {
public:
    Zombie(GameObject& associated);

    void Damage(int damage);

    void Update(float dt) override;
    void Render() override;
    void NotifyCollision(GamaObject& other) override;

private:
    int hitpoints;
    bool hit;
    Sound deathSound;
    Sound hitSound;
    Timer hitTimer;
    Timer deathTimer;
};
