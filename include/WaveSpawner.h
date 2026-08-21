#pragma once

#include "Component.h"

class WaveSpawner : public Component {
public:
    WaveSpawner(GameObject& associated);

    void Update(float dt) override;
    void Render() override;

private:
    int zombieCounter;
    vector<Wave> waves;
    Timer zombieCooldownTimer;
    int currentWave;
};