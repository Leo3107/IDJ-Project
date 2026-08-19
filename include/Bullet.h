#pragma once

#include "Component.h"

class Bullet : public Component {
public:
    Bullet(GameObject& associated, float angle,float speed, int damage, float maxDistance);

    void Update(float dt) override;
    void Render() override;
    
    int GetDamage();

private:
    Vec2 speed;
    int damage;
    float distanceleft;
}