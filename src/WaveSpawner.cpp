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

WaveSpawner::WaveSpawner(GameObject& associated) : Component(associated) {
    // 1: aquecimento, um zumbi por vez.
    waves.push_back(Wave()
        .Wait(2).Zombies(1)
        .Wait(3).Zombies(1)
        .Wait(3).Zombies(1)
        .Wait(2).Zombies(2));

    // 2: ritmo maior, duplas e o primeiro NPC.
    waves.push_back(Wave()
        .Wait(3).Zombies(1)
        .Wait(2.5f).Zombies(2)
        .Wait(2.5f).Zombies(2)
        .Wait(3).NPCs(1)
        .Wait(2).Zombies(2));

    // 3: grupos com NPCs misturados.
    waves.push_back(Wave()
        .Wait(3).Zombies(3)
        .Wait(3).NPCs(1)
        .Wait(2).Zombies(3)
        .Wait(4).NPCs(1).Zombies(4));

    // 4: final, investidas grandes com pausas cada vez menores.
    waves.push_back(Wave()
        .Wait(3).Zombies(4)
        .Wait(4).Zombies(4).NPCs(1)
        .Wait(4).Zombies(5)
        .Wait(3).NPCs(2).Zombies(7));

    currentWave = 0;
}

void WaveSpawner::Update(float dt) {
    if (currentWave >= (int)waves.size()) {
        return;
    }

    waitTimer.Update(dt);
    std::queue<Wave::Command>& commands = waves[currentWave].commands;

    // Executa em sequencia ate a fila esvaziar ou uma espera ainda nao ter acabado,
    // entao comandos de criacao seguidos acontecem todos no mesmo quadro.
    while (!commands.empty()) {
        Wave::Command command = commands.front();

        if (command.type == Wave::Command::WAIT) {
            if (waitTimer.Get() < command.seconds) {
                return;
            }
            waitTimer.Restart();
        } else if (command.type == Wave::Command::SPAWN_ZOMBIE) {
            SpawnZombie();
        } else {
            SpawnNPC();
        }

        commands.pop();
    }

    if (Zombie::GetCount() == 0 && AIController::GetCount() == 0) {
        currentWave++;
        waitTimer.Restart();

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

    Game::GetInstance().GetCurrentState().AddObject(zombie);
}

void WaveSpawner::SpawnNPC() {
    Vec2 position = RandomOffscreenPosition();

    GameObject* npc = new GameObject();
    npc->AddComponent(new Character(*npc, "recursos/img/NPC.png"));
    npc->AddComponent(new AIController(*npc));
    npc->box.x = position.x - npc->box.w / 2;
    npc->box.y = position.y - npc->box.h / 2;

    Game::GetInstance().GetCurrentState().AddObject(npc);
}
