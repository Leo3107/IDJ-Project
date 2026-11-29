#pragma once

#include <vector>

#include "Rect.h"
#include "Component.h"

class GameObject {
public:
    GameObject();
    ~GameObject();

    void Start();

    void Update(float dt);
    void Render();

    bool IsDead();
    void RequestDelete();

    void AddComponent(Component* cpt);
    void RemoveComponent(Component* cpt);
    void NotifyCollision(GameObject& other);

    template <class T>
    T* GetComponent();

    Rect box;
    bool started;
    double angleDeg;
    // Se false, o objeto sempre renderiza antes (atras) dos demais e fica de
    // fora do Y-sorting (usado pelo fundo e pelo tilemap, que nao sao "atores").
    bool ySort;

private:
    std::vector<Component*> components;
    bool isDead;
};

template <class T>
T* GameObject::GetComponent() {
    T* ptr;
    for (int i = 0; i < (int)components.size(); i++) {
        ptr = dynamic_cast<T*>(components[i]);
        if (ptr != nullptr) {
            return ptr;
        }
    }
    return nullptr;
}
