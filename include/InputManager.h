#pragma once

class InputManager{

public:

    void Update();

    bool KeyPress(int key);
    bool KeyRelease(int key);
    bool IsKeyDown(int key);

    bool MousePress(int button);
    bool MouseRelease(int button);
    bool IsMouseDown(int button);

    int GetMouseX();
    int GetMouseY();

    bool QuitRequested();

    InputManager& GetInstance();

private:

InputManager();
~InputManager();

bool mouseState[6];
int MouseUpdate[6];

bool keyState[416];

int keyUpdate[416];

bool quitRequested;
int udateCounter;

int mouseX;
int mouseY;

}