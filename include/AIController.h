#pragma once

class AIController : public Component {
public:
    AIController(GameObject& associated);

    void Update(float dt) override;
    void Render() override;

private:
    int npcConter;
    enum AIState { MOVING, RESTING };
    AIState state;
    Timer restTimer;
    Vec2 destination;
};