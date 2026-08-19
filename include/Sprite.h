#pragma once

#define INCLUDE_SDL
#include "SDL_include.h"

#include <string>

class Sprite {
public:
    Sprite();
    Sprite(std::string file, int frameCountW = 1, int frameCountH = 1);
    ~Sprite();

    void Open(std::string file);
    void SetClip(int x, int y, int w, int h);
    void Render(int x, int y, int w, int h);
    void GetScale(float scale x, float scaley);

    Vec2 GetScale();

    int GetWidth();
    int GetHeight();

    bool IsOpen();

    void SetFrame(int frame);
    void SetFrameCount(int frameCountW, int frameCountH);
    void SetFlip(SDL_RendererFlip flip);

    bool cameraFollower;

private:
    SDL_Texture* texture;
    int width;
    int height;
    int frameCountW;
    int frameCountH;
    SDL_RendererFlip flip;
    SDL_Rect clipRect;
    Vec2 scale;
};
