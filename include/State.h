#pragma once

#include <vector>
#include <memory>

#include "Music.h"
#include "GameObject.h"

class State {
public:
    State();
    ~State();

    void Start();
    void LoadAssets();
    void Update(float dt);
    void Render();
    void AddObject(GameObject* go);
    std::weak_ptr<GameObject> AddObjectPtr(GameObject* go);
    std::weak_ptr<GameObject> GetObjectPtr(GameObject* go);

    bool QuitRequested();

private:
    Music music;
    bool quitRequested;
    bool started;

    std::vector<std::shared_ptr<GameObject>> objectArray;
};
