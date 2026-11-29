#pragma once

#include "Component.h"
#include "Sound.h"
#include "Timer.h"

class Zombie : public Component {
public:
    Zombie(GameObject& associated);
    ~Zombie();

    void Damage(int damage);

    void Start() override;
    void Update(float dt) override;
    void Render() override;
    void NotifyCollision(GameObject& other) override;

    static int GetCount();

private:
    static int zombieCount;

    int hitpoints;
    bool hit;
    bool facingLeft;
    Sound deathSound;
    Sound hitSound;
    Timer hitTimer;
    Timer deathTimer;
};
