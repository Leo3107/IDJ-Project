#pragma once

#include <string>

#include "Component.h"
#include "Animation.h"


class Animator : public Component {
public:
    Animator(GameObject& associated);
    
    void Update(float dt);
    void Render();
    void SetAnimation(std::string name);
    void AddAnimation(std::string name, Animation anim);

private:
    int std::unordered_map<std::string,Animation> animations;
    int frameStart;
    int frameEnd;
    float frameTime;
    int currentFrame;
    float timeElapsed;
};