#include "InputManager.h"

static int KeyIndex(int key) {
    if (key >= 0x40000000) {
        return key - 0x3FFFFF81;
    }
    return key;
}

InputManager& InputManager::GetInstance() {
    static InputManager instance;
    return instance;
}

InputManager::InputManager() {
    for (int i = 0; i < 6; i++) {
        mouseState[i] = false;
        mouseUpdate[i] = 0;
    }

    for (int i = 0; i < 416; i++) {
        keyState[i] = false;
        keyUpdate[i] = 0;
    }

    quitRequested = false;
    updateCounter = 0;
    mouseX = 0;
    mouseY = 0;
}

InputManager::~InputManager() {
}

void InputManager::Update() {
    float mx, my;
    SDL_GetMouseState(&mx, &my);
    mouseX = (int)mx;
    mouseY = (int)my;

    quitRequested = false;
    updateCounter++;

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_EVENT_QUIT:
                quitRequested = true;
                break;

            case SDL_EVENT_KEY_DOWN: {
                if (!event.key.repeat) {
                    int index = KeyIndex(event.key.key);
                    keyState[index] = true;
                    keyUpdate[index] = updateCounter;
                }
                break;
            }

            case SDL_EVENT_KEY_UP: {
                int index = KeyIndex(event.key.key);
                keyState[index] = false;
                keyUpdate[index] = updateCounter;
                break;
            }

            case SDL_EVENT_MOUSE_BUTTON_DOWN:
                mouseState[event.button.button] = true;
                mouseUpdate[event.button.button] = updateCounter;
                break;

            case SDL_EVENT_MOUSE_BUTTON_UP:
                mouseState[event.button.button] = false;
                mouseUpdate[event.button.button] = updateCounter;
                break;

            default:
                break;
        }
    }
}

bool InputManager::KeyPress(int key) {
    int index = KeyIndex(key);
    return keyState[index] && keyUpdate[index] == updateCounter;
}

bool InputManager::KeyRelease(int key) {
    int index = KeyIndex(key);
    return !keyState[index] && keyUpdate[index] == updateCounter;
}

bool InputManager::IsKeyDown(int key) {
    return keyState[KeyIndex(key)];
}

bool InputManager::MousePress(int button) {
    return mouseState[button] && mouseUpdate[button] == updateCounter;
}

bool InputManager::MouseRelease(int button) {
    return !mouseState[button] && mouseUpdate[button] == updateCounter;
}

bool InputManager::IsMouseDown(int button) {
    return mouseState[button];
}

int InputManager::GetMouseX() {
    return mouseX;
}

int InputManager::GetMouseY() {
    return mouseY;
}

bool InputManager::QuitRequested() {
    return quitRequested;
}
