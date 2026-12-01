#pragma once

#define INCLUDE_SDL
#include "SDL_include.h"

#include <memory>
#include <string>

#include "Vec2.h"

class Sprite {
public:
    Sprite();
    Sprite(std::string file, int frameCountW = 1, int frameCountH = 1);
    ~Sprite();

    void Open(std::string file);
    void SetClip(int x, int y, int w, int h);
    void Render(int x, int y, int w, int h, float angle = 0);

    int GetWidth();
    int GetHeight();

    bool IsOpen();

    void SetFrame(int frame);
    void SetFrameCount(int frameCountW, int frameCountH);

    void SetScale(float scaleX, float scaleY);
    Vec2 GetScale();
    void SetFlip(SDL_FlipMode flip);

    bool cameraFollower;

private:
    std::shared_ptr<SDL_Texture> texture;
    int width;
    int height;
    int frameCountW;
    int frameCountH;
    SDL_FlipMode flip;
    SDL_Rect clipRect;
    Vec2 scale;
};
