#pragma once

#include <vector>

#include "Component.h"
#include "Timer.h"
#include "Vec2.h"
#include "Wave.h"

class WaveSpawner : public Component {
public:
    WaveSpawner(GameObject& associated);

    void Update(float dt) override;
    void Render() override;

private:
    Vec2 RandomOffscreenPosition();
    void SpawnZombie();
    void SpawnNPC();

    std::vector<Wave> waves;
    Timer waitTimer;
    int currentWave;
};
