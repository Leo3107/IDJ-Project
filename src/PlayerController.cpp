#include "PlayerController.h"

void PlayerController::Update(float dt){
    if (InputManager::GetInstance().IsKeyDown(SDLK_w)){
        associated.box.y -= linearSpeed * dt;
    }
    if (InputManager::GetInstance().IsKeyDown(SDLK_s)){
        associated.box.y += linearSpeed * dt;
    }
    if (InputManager::GetInstance().IsKeyDown(SDLK_a)){
        associated.box.x -= linearSpeed * dt;
    }
    if (InputManager::GetInstance().IsKeyDown(SDLK_d)){
        associated.box.x += linearSpeed * dt;
    }
    if(InputManager::GetInstance().MousePress(LEFT_MOUSE_BUTTON)){
        Gun* gun = associated.GetComponent<Gun>();
        if(gun != nullptr){
            gun->Shoot(associated.box.Center());
        }
    }

}