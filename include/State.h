#pragma once

#include "Sprite.h"
#include "Music.h"

class State {
public:
    State();
    ~State();

    void LoadAssets();
    void Update(float dt);
    void Render();
    void AddObject(GameObject* go);

    bool QuitRequested();

private:
    Sprite bg;
    Music music;
    bool quitRequested;
    std::vector<std::unique_ptr<GameObject>> ObjectArray;
};
