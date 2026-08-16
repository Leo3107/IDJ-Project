#include "Animator.h"
#include "GameObject.h"
#include "SpriteRenderer.h"


Animator::Animator(GameObject& associated){
    Component::~Component();
    frameStart = 0;
    frameEnd = 0;
    frameTime = 0;
    currentFrame = 0;
    timeElapsed = 0;
}

void Animator::Update(float dt){
    if(frameTime == 0){
        return;
    }
    if(frameTime != 0){
        timeElapsed++;
    }
    if(timeElapsed > frameTime){
        currentFrame++;
        timeElapsed -= frameTime;
    }
    if(currentFrame > frameEnd){
        currentFrame =frameStart;
    }


}

void Animation::Render(){

}

void Animation::SetAnimation(std::string name){

}

void Animation::AddAnimation(std::string name, Animation anim){
        if (animations.find(name) == animations.end()) {
            animations.insert({name, anim});
}
}
