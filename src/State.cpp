#define INCLUDE_SDL
#include "SDL_include.h"

#include "State.h"
#include "SpriteRenderer.h"
#include "Zombie.h"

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

    GameObject* zombie = new GameObject();
    Zombie* zombieComponent = new Zombie(*zombie);
    zombie->AddComponent(zombieComponent);
    zombie->box.x = 600;
    zombie->box.y = 450;
    AddObject(zombie);

    GameObject* zombie2 = new GameObject();
    Zombie* zombieComponent = new Zombie(*zombie2);
    zombie->AddComponent(zombieComponent);
    zombie->box.x = 200;
    zombie->box.y = 200;
    AddObject(zombie2);

    GameObject* zombie3 = new GameObject();
    Zombie* zombieComponent = new Zombie(*zombie3);
    zombie->AddComponent(zombieComponent);
    zombie->box.x = 300;
    zombie->box.y = 300;
    AddObject(zombie3);

    GameObject* TileMapObject = new GameObject();
    TileSet* tileSet = new TileSet("recursos/img/tileset.png", 16, 16);
    TileMap* tileMap = new TileMap(*TileMapObject, "recursos/map/tileMap.txt", tileSet);
    TileMapObject->AddComponent(tileMap);
    TileMapObject->box.x = 0;
    TileMapObject->box.y = 0;
    AddObject(TileMapObject);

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
