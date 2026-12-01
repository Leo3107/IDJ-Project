#include "State.h"

#include <algorithm>

State::State() {
    popRequested = false;
    quitRequested = false;
    started = false;
}

State::~State() {
    objectArray.clear();
}

std::weak_ptr<GameObject> State::AddObject(GameObject* object) {
    std::shared_ptr<GameObject> sharedObject(object);
    objectArray.push_back(sharedObject);

    if (started) {
        sharedObject->Start();
    }

    return std::weak_ptr<GameObject>(sharedObject);
}

std::weak_ptr<GameObject> State::GetObjectPtr(GameObject* object) {
    for (int i = 0; i < (int)objectArray.size(); i++) {
        if (objectArray[i].get() == object) {
            return std::weak_ptr<GameObject>(objectArray[i]);
        }
    }
    return std::weak_ptr<GameObject>();
}

bool State::PopRequested() {
    return popRequested;
}

bool State::QuitRequested() {
    return quitRequested;
}

void State::StartArray() {
    // Indices porque um Start pode adicionar novos objetos ao vetor.
    for (int i = 0; i < (int)objectArray.size(); i++) {
        objectArray[i]->Start();
    }
}

void State::UpdateArray(float dt) {
    for (int i = 0; i < (int)objectArray.size(); i++) {
        objectArray[i]->Update(dt);
    }
}

void State::RenderArray() {
    std::vector<GameObject*> sorted;

    for (int i = 0; i < (int)objectArray.size(); i++) {
        GameObject* go = objectArray[i].get();

        if (go->ySort) {
            sorted.push_back(go);
        } else {
            go->Render();
        }
    }

    // Y/Z sorting: quem tem a base (box.y + box.h) mais embaixo na tela e
    // desenhado por ultimo, ficando por cima.
    std::sort(sorted.begin(), sorted.end(), [](GameObject* a, GameObject* b) {
        return (a->box.y + a->box.h) < (b->box.y + b->box.h);
    });

    for (int i = 0; i < (int)sorted.size(); i++) {
        sorted[i]->Render();
    }
}
