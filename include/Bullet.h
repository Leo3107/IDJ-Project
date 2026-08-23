#pragma once

#include "Component.h"
#include "Vec2.h"

class Bullet : public Component {
public:
    Bullet(GameObject& associated, float angle, float speed, int damage, float maxDistance);

    void Update(float dt) override;
    void Render() override;

    void NotifyCollision(GamaObject& other) override;

    int GetDamage();
    bool targetsPlayer;

private:
    Vec2 speed;
    float distanceLeft;
    int damage;
};
