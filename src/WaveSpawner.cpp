#include "WaveSpawner.h"
#include "GameObject.h"
#include "Zombie.h"
#include "Character.h"
#include "AIController.h"
#include "Game.h"
#include "State.h"
#include "Camera.h"

#include <cstdlib>

static const float DEG_TO_RAD = 0.017453292519943295f;
// Maior que metade da diagonal da janela 1200x900 (750), entao nasce fora da tela.
static const float SPAWN_DISTANCE = 850.0f;
static const int ZOMBIES_PER_NPC = 3;

WaveSpawner::WaveSpawner(GameObject& associated) : Component(associated) {
    waves.push_back(Wave(3, 2.0f));
    waves.push_back(Wave(6, 1.5f));
    waves.push_back(Wave(10, 1.0f));

    zombieCounter = 0;
    currentWave = 0;
}

void WaveSpawner::Update(float dt) {
    if (currentWave >= (int)waves.size()) {
        return;
    }

    zombieCooldownTimer.Update(dt);
    const Wave& wave = waves[currentWave];

    if (zombieCounter < wave.zombies) {
        if (zombieCooldownTimer.Get() > wave.cooldown) {
            SpawnZombie();
            zombieCounter++;

            if (zombieCounter % ZOMBIES_PER_NPC == 0) {
                SpawnNPC();
            }

            zombieCooldownTimer.Restart();
        }
    } else if (Zombie::GetCount() == 0 && AIController::GetCount() == 0) {
        currentWave++;
        zombieCounter = 0;
        zombieCooldownTimer.Restart();

        if (currentWave >= (int)waves.size()) {
            associated.RequestDelete();
        }
    }
}

void WaveSpawner::Render() {
}

Vec2 WaveSpawner::RandomOffscreenPosition() {
    Vec2 screenCenter = Game::GetInstance().GetCamera().pos + Vec2(600, 450);
    float angle = (rand() % 360) * DEG_TO_RAD;

    return screenCenter + Vec2(SPAWN_DISTANCE, 0).Rotated(angle);
}

void WaveSpawner::SpawnZombie() {
    Vec2 position = RandomOffscreenPosition();

    GameObject* zombie = new GameObject();
    zombie->AddComponent(new Zombie(*zombie));
    zombie->box.x = position.x - zombie->box.w / 2;
    zombie->box.y = position.y - zombie->box.h / 2;

    Game::GetInstance().GetState().AddObject(zombie);
}

void WaveSpawner::SpawnNPC() {
    Vec2 position = RandomOffscreenPosition();

    GameObject* npc = new GameObject();
    npc->AddComponent(new Character(*npc, "recursos/img/NPC.png"));
    npc->AddComponent(new AIController(*npc));
    npc->box.x = position.x - npc->box.w / 2;
    npc->box.y = position.y - npc->box.h / 2;

    Game::GetInstance().GetState().AddObject(npc);
}
