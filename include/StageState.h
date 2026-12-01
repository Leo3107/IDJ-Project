#pragma once

#include "State.h"
#include "Music.h"

class TileSet;

class StageState : public State {
public:
    StageState();
    ~StageState();

    void LoadAssets() override;
    void Update(float dt) override;
    void Render() override;

    void Start() override;
    void Pause() override;
    void Resume() override;

private:
    // Apenas referencia: quem libera o TileSet e o TileMap.
    TileSet* tileSet;
    Music backgroundMusic;
};
