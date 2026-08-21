#include "PlayerController.h"
#include "GameObject.h"
#include "Character.h"
#include "InputManager.h"
#include "Game.h"
#include "Camera.h"

PlayerController::PlayerController(GameObject& associated) : Component(associated) {
}

void PlayerController::Start() {
}

void PlayerController::Update(float dt) {
    (void)dt;

    Character* character = associated.GetComponent<Character>();
    if (character == nullptr) {
        return;
    }

    InputManager& input = InputManager::GetInstance();

    Vec2 dir(0, 0);

    if (input.IsKeyDown(SDLK_W)) {
        dir.y -= 1;
    }
    if (input.IsKeyDown(SDLK_S)) {
        dir.y += 1;
    }
    if (input.IsKeyDown(SDLK_A)) {
        dir.x -= 1;
    }
    if (input.IsKeyDown(SDLK_D)) {
        dir.x += 1;
    }

    if (dir.x != 0 || dir.y != 0) {
        character->Issue(Character::Command(Character::Command::MOVE, dir.x, dir.y));
    }

    if (input.MousePress(LEFT_MOUSE_BUTTON)) {
        Vec2 camPos = Game::GetInstance().GetCamera().pos;
        Vec2 mouseWorldPos(input.GetMouseX() + camPos.x, input.GetMouseY() + camPos.y);
        character->Issue(Character::Command(Character::Command::SHOOT, mouseWorldPos.x, mouseWorldPos.y));
    }
}

void PlayerController::Render() {
}
