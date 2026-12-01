#define INCLUDE_SDL
#include "SDL_include.h"

#include "TitleState.h"
#include "StageState.h"
#include "SpriteRenderer.h"
#include "Text.h"
#include "InputManager.h"
#include "Game.h"
#include "Camera.h"

static const float BLINK_INTERVAL = 0.5f;

// A fase move a camera; a tela de titulo precisa dela parada na origem.
static void ResetCamera() {
    Camera& camera = Game::GetInstance().GetCamera();
    camera.Unfollow();
    camera.pos = Vec2(0, 0);
}

TitleState::TitleState() {
    LoadAssets();
}

TitleState::~TitleState() {
}

void TitleState::LoadAssets() {
    GameObject* title = new GameObject();
    title->AddComponent(new SpriteRenderer(*title, "recursos/img/Title.png"));
    title->ySort = false;
    AddObject(title);

    GameObject* instruction = new GameObject();
    SDL_Color white = { 255, 255, 255, 255 };
    instruction->AddComponent(new Text(*instruction, "recursos/font/neodgm.ttf", 40, Text::BLENDED,
                                       "Pressione ESPAÇO para continuar", white, BLINK_INTERVAL));
    instruction->box.x = (1200 - instruction->box.w) / 2;
    instruction->box.y = 430;
    AddObject(instruction);
}

void TitleState::Start() {
    ResetCamera();
    StartArray();
    started = true;
}

void TitleState::Pause() {
}

void TitleState::Resume() {
    ResetCamera();
}

void TitleState::Update(float dt) {
    InputManager& input = InputManager::GetInstance();

    if (input.QuitRequested() || input.KeyPress(ESCAPE_KEY)) {
        quitRequested = true;
    }

    if (input.KeyPress(SDLK_SPACE)) {
        Game::GetInstance().Push(new StageState());
    }

    UpdateArray(dt);
}

void TitleState::Render() {
    RenderArray();
}
