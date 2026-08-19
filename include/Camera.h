#pragma once

#include "Vec2.h"

class GameObject;

class Camera {
public:
    void Follow(GameObject* newFocus);
    void Unfollow();
    void Update(float dt);

    Vec2 pos;
    Vec2 speed;

private:
    GameObject* focus = nullptr;
};
