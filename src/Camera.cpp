#include "Camera.h"
#include "GameObject.h"
#include "InputManager.h"

void Camera::Follow(GameObject* newFocus) {
    focus = newFocus;
}

void Camera::Unfollow() {
    focus = nullptr;
}

void Camera::Update(float dt) {
    if (focus != nullptr) {
        pos.x = focus->box.x + focus->box.w / 2 - 1200.0f / 2;
        pos.y = focus->box.y + focus->box.h / 2 - 900.0f / 2;
        return;
    }

    InputManager& input = InputManager::GetInstance();
    float camSpeed = 300.0f;

    speed = Vec2(0, 0);

    if (input.IsKeyDown(LEFT_ARROW_KEY)) {
        speed.x = -camSpeed;
    }
    if (input.IsKeyDown(RIGHT_ARROW_KEY)) {
        speed.x = camSpeed;
    }
    if (input.IsKeyDown(UP_ARROW_KEY)) {
        speed.y = -camSpeed;
    }
    if (input.IsKeyDown(DOWN_ARROW_KEY)) {
        speed.y = camSpeed;
    }

    pos += speed * dt;
}
