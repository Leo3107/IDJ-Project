#pragma once

#include "Component.h"
#include "Sound.h"
#include "Vec2.h"
#include "Timer.h"

class Character : public Component {
public:
    Character(GameObject& associated, std::string sprite
    virtual ~Character();

    virtual void Update(float dt);
    virtual void Render();
    virtual void Start();
    class Command {
    public:
        Command(CommandType type, float x, float y);
        enum CommandType {
            MOVE,
            SHOOT
        };
        CommandType type;
        Vec2 pos;

    }
    void Issue(Command task);
    Character* Player;

private:
    std::weak_ptr<GameObject> gun;
    std::queue<Command> taskQueue;
    Vec2 speed;
    float linearSpeed;
    int hp;
    Timer deathTimer;

}