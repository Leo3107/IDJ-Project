#define INCLUDE_SDL
#include "SDL_include.h"

#include "State.h"
#include "SpriteRenderer.h"
#include "WaveSpawner.h"
#include "Collision.h"
#include "TileSet.h"
#include "TileMap.h"
#include "Character.h"
#include "PlayerController.h"
#include "InputManager.h"
#include "Game.h"
#include "Camera.h"
#include "Collider.h"

#include <algorithm>

static const float DEG_TO_RAD = 0.017453292519943295f;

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
    Character::player = characterComponent;

    Game::GetInstance().GetCamera().Follow(character);

    GameObject* waveSpawner = new GameObject();
    waveSpawner->AddComponent(new WaveSpawner(*waveSpawner));
    AddObject(waveSpawner);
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

    for (int i = 0; i < (int)objectArray.size(); i++) {
        objectArray[i]->Update(dt);
    }

    // j comeca em i + 1 para testar cada par uma unica vez. Os colisores sao
    // buscados a cada par porque uma notificacao pode remover um deles.
    for (int i = 0; i < (int)objectArray.size(); i++) {
        for (int j = i + 1; j < (int)objectArray.size(); j++) {
            GameObject& a = *objectArray[i];
            GameObject& b = *objectArray[j];
            Collider* colliderA = a.GetComponent<Collider>();
            Collider* colliderB = b.GetComponent<Collider>();

            if (a.IsDead() || b.IsDead() || colliderA == nullptr || colliderB == nullptr) {
                continue;
            }

            if (Collision::IsColliding(colliderA->box, colliderB->box,
                    (float)a.angleDeg * DEG_TO_RAD, (float)b.angleDeg * DEG_TO_RAD)) {
                a.NotifyCollision(b);
                b.NotifyCollision(a);
            }
        }
    }

    for (int i = (int)objectArray.size() - 1; i >= 0; i--) {
        if (objectArray[i]->IsDead()) {
            objectArray.erase(objectArray.begin() + i);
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
