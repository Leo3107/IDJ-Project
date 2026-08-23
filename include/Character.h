#pragma once

#include <string>
#include <queue>
#include <memory>

#include "Component.h"
#include "Vec2.h"
#include "Timer.h"

class Character : public Component {
public:
    Character(GameObject& associated, std::string sprite);
    ~Character();

    void Start() override;
    void Update(float dt) override;
    void Render() override;
    void NotifyCollision(GamaObject& other) override;

    class Command {
    public:
        enum CommandType {
            MOVE,
            SHOOT
        };

        Command(CommandType type, float x, float y);

        CommandType type;
        Vec2 pos;
    };

    void Issue(Command task);

    static Character* player;

private:
    std::weak_ptr<GameObject> gun;
    std::queue<Command> taskQueue;
    Vec2 speed;
    float linearSpeed;
    int hp;
    Timer deathTimer;
};
