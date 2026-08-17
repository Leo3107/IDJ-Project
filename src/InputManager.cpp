#include "InputManager.h"

#define LEFT_ARROW_KEY SDLK_LEFT
#define RIGHT_ARROW_KEY SDLK_RIGHT
#define UP_ARROW_KEY SDLK_UP
#define DOWN_ARROW_KEY SDLK_DOWN
#define ESCAPE_KEY SDLK_ESCAPE
#define LEFT_MOUSE_BUTTON SDL_BUTTON_LEFT


InputManager& InputManager::GetInstance(){
    static InputManager& inputManager;
}

InputManager::InputManager(){
    bool mouseState[6] = {false, false, false, false, false, false};
    int MouseUpdate[6] = {0, 0, 0, 0, 0, 0};
    bool keyState[416] = {false};
    int keyUpdate[416] = {0};
    quitRequested = false;
    udateCounter = 0;
    mouseX = 0;
    mouseY = 0;

}

void Update(){

}