#include "WaveSpawner.h

WaveSpawner::WaveSpawner(GameObject& associated) : Component(associated) {
    zombieCounter = 3;
    currentWave = 0;
    zombieCooldownTimer.Restart();
}
 
WaveSpawner::Update(float dt) {

}

WaveSpawner::Render() {

}
