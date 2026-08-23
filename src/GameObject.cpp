#include "GameObject.h"

GameObject::GameObject() {
    isDead = false;
    started = false;
    angleDeg = 0;
    ySort = true;
}

void GameObject::Start() {
    for (int i = 0; i < (int)components.size(); i++) {
        components[i]->Start();
    }
    started = true;
}

GameObject::~GameObject() {
    for (int i = (int)components.size() - 1; i >= 0; i--) {
        delete *(components.begin() + i);
    }
    components.clear();
}

void GameObject::Update(float dt) {
    for (int i = 0; i < (int)components.size(); i++) {
        components[i]->Update(dt);
    }
}

void GameObject::Render() {
    for (int i = 0; i < (int)components.size(); i++) {
        components[i]->Render();
    }
}

bool GameObject::IsDead() {
    return isDead;
}

void GameObject::RequestDelete() {
    isDead = true;
}

void GameObject::AddComponent(Component* cpt) {
    components.push_back(cpt);
    if (started) {
        cpt->Start();
    }
}

void GameObject::RemoveComponent(Component* cpt) {
    for (auto it = components.begin(); it != components.end(); ++it) {
        if (*it == cpt) {
            components.erase(it);
            break;
        }
    }
}

void GameObject::NotifyCollision(GamaObject& other){
    for (int i = 0; i < (int)components.size(); i++) {
        components[i]->NotifyCollision(other);
    }
}
