#pragma once

#include <string>
#include <unordered_map>

#include "Component.h"
#include "Animation.h"

class Animator : public Component {
public:
    Animator(GameObject& associated);

    void Update(float dt) override;
    void Render() override;
    void SetAnimation(std::string name);
    void AddAnimation(std::string name, Animation anim);

private:
    std::unordered_map<std::string, Animation> animations;
    int frameStart;
    int frameEnd;
    float frameTime;
    int currentFrame;
    float timeElapsed;
    std::string current;
    SDL_FlipMode currentFlip;
};
