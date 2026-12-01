#define INCLUDE_SDL
#include "SDL_include.h"

#include "EndState.h"
#include "TitleState.h"
#include "GameData.h"
#include "SpriteRenderer.h"
#include "Text.h"
#include "InputManager.h"
#include "Game.h"
#include "Camera.h"

// A fase move a camera; a tela final precisa dela parada na origem.
static void ResetCamera() {
    Camera& camera = Game::GetInstance().GetCamera();
    camera.Unfollow();
    camera.pos = Vec2(0, 0);
}

EndState::EndState() {
    LoadAssets();
}

EndState::~EndState() {
}

void EndState::LoadAssets() {
    bool victory = GameData::playerVictory;

    GameObject* background = new GameObject();
    background->AddComponent(new SpriteRenderer(*background,
        victory ? "recursos/img/Win.png" : "recursos/img/Lose.png"));
    background->ySort = false;
    AddObject(background);

    backgroundMusic.Open(victory ? "recursos/audio/endStateWin.ogg" : "recursos/audio/endStateLose.ogg");

    GameObject* instruction = new GameObject();
    SDL_Color white = { 255, 255, 255, 255 };
    instruction->AddComponent(new Text(*instruction, "recursos/font/neodgm.ttf", 32, Text::BLENDED,
                                       "Pressione ESC para sair ou ESPAÇO para jogar de novo", white));
    instruction->box.x = (1200 - instruction->box.w) / 2;
    instruction->box.y = 440;
    AddObject(instruction);
}

void EndState::Start() {
    ResetCamera();
    backgroundMusic.Play();
    StartArray();
    started = true;
}

void EndState::Pause() {
}

void EndState::Resume() {
    ResetCamera();
}

void EndState::Update(float dt) {
    InputManager& input = InputManager::GetInstance();

    if (input.QuitRequested() || input.KeyPress(ESCAPE_KEY)) {
        quitRequested = true;
    }

    if (input.KeyPress(SDLK_SPACE)) {
        popRequested = true;
        Game::GetInstance().Push(new TitleState());
    }

    UpdateArray(dt);
}

void EndState::Render() {
    RenderArray();
}
