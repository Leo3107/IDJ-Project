#define INCLUDE_SDL
#include "SDL_include.h"

#include "State.h"

State::State() {
    quitRequested = false;
    LoadAssets();
}

State::~State(){
    
}

void State::LoadAssets() {
    bg.Open("recursos/img/Background.png");

    music.Open("recursos/audio/BGM.wav");
    music.Play();
}

void State::Update(float dt) {
    (void)dt;

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
            quitRequested = true;
        }
    }
}

void State::Render() {
    bg.Render(0, 0);
}

bool State::QuitRequested() {
    return quitRequested;
}
