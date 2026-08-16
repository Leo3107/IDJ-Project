#pragma once

#include <vector>
#include <memory>

#include "Music.h"
#include "GameObject.h"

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
    Music music;
    bool quitRequested;
    std::vector<std::unique_ptr<GameObject>> objectArray;
};
