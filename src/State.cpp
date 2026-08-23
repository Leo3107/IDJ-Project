#define INCLUDE_SDL
#include "SDL_include.h"

#include "State.h"
#include "SpriteRenderer.h"
#include "Zombie.h"
#include "TileSet.h"
#include "TileMap.h"
#include "Character.h"
#include "PlayerController.h"
#include "InputManager.h"
#include "Game.h"
#include "Camera.h"
#include "Collider.h"

#include <algorithm>

State::State() {
    quitRequested = false;
    started = false;

    LoadAssets();

    GameObject* character = new GameObject();
    Character* characterComponent = new Character(*character, "recursos/img/Player.png");
    character->AddComponent(characterComponent);
    character->box.x = 1280;
    character->box.y = 1280;
    character->AddComponent(new PlayerController(*character));
    AddObject(character);

    Game::GetInstance().GetCamera().Follow(character);
}

void State::Start() {
    for (int i = 0; i < (int)objectArray.size(); i++) {
        objectArray[i]->Start();
    }
    started = true;
}

State::~State() {
    objectArray.clear();
}

void State::LoadAssets() {
    GameObject* bg = new GameObject();
    SpriteRenderer* bgRenderer = new SpriteRenderer(*bg, "recursos/img/Background.png");
    bgRenderer->SetCameraFollower(true);
    bg->AddComponent(bgRenderer);
    bg->ySort = false;
    AddObject(bg);

    GameObject* tileMapObject = new GameObject();
    TileSet* tileSet = new TileSet(64, 64, "recursos/img/Tileset.png");
    TileMap* tileMap = new TileMap(*tileMapObject, "recursos/map/map.txt", tileSet);
    tileMapObject->AddComponent(tileMap);
    tileMapObject->box.x = 0;
    tileMapObject->box.y = 0;
    tileMapObject->ySort = false;
    AddObject(tileMapObject);

    music.Open("recursos/audio/BGM.wav");
    music.Play();
}

void State::Update(float dt) {
    InputManager& input = InputManager::GetInstance();

    if (input.QuitRequested() || input.KeyPress(ESCAPE_KEY)) {
        quitRequested = true;
    }

    Game::GetInstance().GetCamera().Update(dt);

    if (input.KeyPress(SDLK_SPACE)) {
        Vec2 camPos = Game::GetInstance().GetCamera().pos;

        GameObject* zombie = new GameObject();
        Zombie* zombieComponent = new Zombie(*zombie);
        zombie->AddComponent(zombieComponent);
        zombie->box.x = input.GetMouseX() + camPos.x;
        zombie->box.y = input.GetMouseY() + camPos.y;
        AddObject(zombie);
    }

    for (int i = 0; i < (int)objectArray.size(); i++) {
        objectArray[i]->Update(dt);
    }

    for (int i = (int)objectArray.size() - 1; i >= 0; i--) {
        if (objectArray[i]->IsDead()) {
            objectArray.erase(objectArray.begin() + i);
        }
    }

     for (int i = 0; i < (int)objectArray.size(); i++) {
        for(int j = 0; j < (int)objectArray[i]->GetComponents().size(); j++) {
            if(objectArray[i]->GetComponents()->GetCollider() && objectArray[i]->GetComponents()->GetCollider() == objectArray[j]->GetComponents()->GetCollider() && j != i) {
                objectArray[i]->GetComponents()->GetCollider()->NotifyCollision(*objectArray[j]);
                objectArray[j]->GetComponents()->GetCollider()->NotifyCollision(*objectArray[i]);
            }
        }
    }
}

void State::Render() {
    std::vector<GameObject*> sorted;

    for (int i = 0; i < (int)objectArray.size(); i++) {
        GameObject* go = objectArray[i].get();

        if (go->ySort) {
            sorted.push_back(go);
        } else {
            go->Render();
        }
    }

    // Y/Z sorting: quem tem a base (box.y + box.h) mais embaixo na tela e
    // desenhado por ultimo, ficando por cima. Da a impressao de profundidade
    // (personagem atras/na frente de zumbis dependendo da posicao).
    std::sort(sorted.begin(), sorted.end(), [](GameObject* a, GameObject* b) {
        return (a->box.y + a->box.h) < (b->box.y + b->box.h);
    });

    for (int i = 0; i < (int)sorted.size(); i++) {
        sorted[i]->Render();
    }
}

bool State::QuitRequested() {
    return quitRequested;
}

std::weak_ptr<GameObject> State::AddObject(GameObject* go) {
    std::shared_ptr<GameObject> sharedGo(go);
    objectArray.push_back(sharedGo);

    if (started) {
        sharedGo->Start();
    }

    return std::weak_ptr<GameObject>(sharedGo);
}

std::weak_ptr<GameObject> State::GetObjectPtr(GameObject* go) {
    for (int i = 0; i < (int)objectArray.size(); i++) {
        if (objectArray[i].get() == go) {
            return std::weak_ptr<GameObject>(objectArray[i]);
        }
    }
    return std::weak_ptr<GameObject>();
}
