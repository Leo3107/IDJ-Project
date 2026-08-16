#pragma once

class GameObject{
    public:
    GameObject();
    ~GameObject();

    void Update(float dt);
    void Render();
    bool IsDead();
    void RequestDelete();
    void AddComponent(Componet* cpt);
    void RemoveComponent(Componet* cpt);
    T* GetComponent<T>();

    Rect box;

    protected:
    std::vector <Component*> components;
    bool isDead;
};

class Component {
public:
    Component(GameObject& associated);
    virtual ~Component();

    virtual void Update(float dt) = 0;
    virtual void Render() = 0;

protected:
    GameObject& associated;
};
