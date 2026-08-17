#define INCLUDE_SDL
#include "SDL_include.h"

#include "State.h"
#include "SpriteRenderer.h"
#include "Zombie.h"
#include "TileSet.h"
#include "TileMap.h"
#include "InputManager.h"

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
    bg->AddComponent(bgRenderer);
    AddObject(bg);

    GameObject* tileMapObject = new GameObject();
    TileSet* tileSet = new TileSet(64, 64, "recursos/img/Tileset.png");
    TileMap* tileMap = new TileMap(*tileMapObject, "recursos/map/map.txt", tileSet);
    tileMapObject->AddComponent(tileMap);
    tileMapObject->box.x = 0;
    tileMapObject->box.y = 0;
    AddObject(tileMapObject);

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
    if (InputManager::KeyPress(SDLK_ESCAPE)) {
        quitRequested = true;
    }
    if(InputManager::KeyPress(" ")) {
        GameObject* zombie = new GameObject();
    Zombie* zombieComponent = new Zombie(*zombie);
    zombie->AddComponent(zombieComponent);
    zombie->box.x = InputManager::GetMouseX();
    zombie->box.y = InputManager::GetMouseY();
    AddObject(zombie);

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
