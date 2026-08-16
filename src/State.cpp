#define INCLUDE_SDL
#include "SDL_include.h"

#include "State.h"
#include "SpriteRenderer.h"

State::State() {
    quitRequested = false;
    LoadAssets();
}

State::~State() {
    objectArray.clear();
}

void State::LoadAssets() {
    GameObject* bg = new GameObject();
    SpriteRenderer* bgRenderer = new SpriteRenderer(*bg, "recursos/img/Background.png");
    SpriteRenderer* zbRenderer = new SpriteRenderer(*bg, "recursos/img/Enemy.png", 600, 450);
    bg->AddComponent(bgRenderer);
    AddObject(bg);
    zb->AddComponent(zbRenderer);
    AddObject(zb);

    music.Open("recursos/audio/BGM.wav");
    music.Play();
}

void State::Update(float dt) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
            quitRequested = true;
        }
    }

    for (int i = 0; i < (int)objectArray.size(); i++) {
        objectArray[i]->Update(dt);
    }

    for (int i = (int)objectArray.size() - 1; i >= 0; i--) {
        if (objectArray[i]->IsDead()) {
            objectArray.erase(objectArray.begin() + i);
        }
    }
}

void State::Render() {
    for (int i = 0; i < (int)objectArray.size(); i++) {
        objectArray[i]->Render();
    }
}

bool State::QuitRequested() {
    return quitRequested;
}

void State::AddObject(GameObject* go) {
    objectArray.emplace_back(go);
}
