#define INCLUDE_SDL
#include "SDL_include.h"

#include "StageState.h"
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
#include "EndState.h"
#include "GameData.h"

static const float DEG_TO_RAD = 0.017453292519943295f;

StageState::StageState() {
    tileSet = nullptr;
}

StageState::~StageState() {
    // O foco da camera e um objeto deste estado, que esta prestes a ser destruido.
    Game::GetInstance().GetCamera().Unfollow();
}

void StageState::LoadAssets() {
    GameObject* bg = new GameObject();
    SpriteRenderer* bgRenderer = new SpriteRenderer(*bg, "recursos/img/Background.png");
    bgRenderer->SetCameraFollower(true);
    bg->AddComponent(bgRenderer);
    bg->ySort = false;
    AddObject(bg);

    GameObject* tileMapObject = new GameObject();
    tileSet = new TileSet(64, 64, "recursos/img/Tileset.png");
    TileMap* tileMap = new TileMap(*tileMapObject, "recursos/map/map.txt", tileSet);
    tileMapObject->AddComponent(tileMap);
    tileMapObject->box.x = 0;
    tileMapObject->box.y = 0;
    tileMapObject->ySort = false;
    AddObject(tileMapObject);

    backgroundMusic.Open("recursos/audio/BGM.wav");
}

void StageState::Start() {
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

    backgroundMusic.Play();

    StartArray();
    started = true;
}

void StageState::Pause() {
}

void StageState::Resume() {
}

void StageState::Update(float dt) {
    InputManager& input = InputManager::GetInstance();

    if (input.QuitRequested()) {
        quitRequested = true;
    }

    // ESC desempilha a fase e volta para a tela de titulo.
    if (input.KeyPress(ESCAPE_KEY)) {
        popRequested = true;
    }

    Game::GetInstance().GetCamera().Update(dt);

    UpdateArray(dt);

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

    // Se a fase ja esta saindo (ESC ou janela fechada), nao ha fim de jogo a avaliar.
    if (popRequested || quitRequested) {
        return;
    }

    // O WaveSpawner se remove quando a ultima wave acaba.
    bool wavesOver = true;
    for (int i = 0; i < (int)objectArray.size(); i++) {
        if (objectArray[i]->GetComponent<WaveSpawner>() != nullptr) {
            wavesOver = false;
        }
    }

    // Character::player so vira nullptr depois da animacao de morte. Enquanto
    // o jogador estiver morrendo, o fim das waves nao conta como vitoria.
    Character* player = Character::player;
    bool defeat = player == nullptr;
    bool victory = !defeat && player->IsAlive() && wavesOver;

    if (defeat || victory) {
        GameData::playerVictory = victory;
        popRequested = true;
        Game::GetInstance().Push(new EndState());
    }
}

void StageState::Render() {
    RenderArray();
}
