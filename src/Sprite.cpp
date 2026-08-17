#define INCLUDE_SDL
#include "SDL_include.h"

#include "Sprite.h"
#include "Resources.h"
#include "Game.h"

#include <algorithm>

Sprite::Sprite() {
    texture = nullptr;
    width = 0;
    height = 0;
    frameCountW = 1;
    frameCountH = 1;
}

Sprite::Sprite(std::string file, int frameCountW, int frameCountH) {
    texture = nullptr;
    width = 0;
    height = 0;
    this->frameCountW = frameCountW;
    this->frameCountH = frameCountH;
    Open(file);
}

Sprite::~Sprite() {
    
}

void Sprite::Open(std::string file) {
    texture = Resources::GetImage(file);
    if (texture == nullptr) {
        return;
    }

    float texW, texH;
    SDL_GetTextureSize(texture, &texW, &texH);
    width = (int)texW;
    height = (int)texH;

    SetClip(0, 0, width, height);
}

void Sprite::SetClip(int x, int y, int w, int h) {
    clipRect.x = x;
    clipRect.y = y;
    clipRect.w = w;
    clipRect.h = h;
}

void Sprite::Render(int x, int y, int w, int h) {
    if (texture == nullptr) {
        return;
    }

    SDL_FRect srcRect{ (float)clipRect.x, (float)clipRect.y, (float)clipRect.w, (float)clipRect.h };
    SDL_FRect dstRect{ (float)x, (float)y, (float)w, (float)h };

    SDL_RenderTexture(Game::GetInstance().GetRenderer(), texture, &srcRect, &dstRect);
}

int Sprite::GetWidth() {
    return width / frameCountW;
}

int Sprite::GetHeight() {
    return height / frameCountH;
}

bool Sprite::IsOpen() {
    return texture != nullptr;
}

void Sprite::SetFrame(int frame) {
    int frameW = width / frameCountW;
    int frameH = height / frameCountH;

    int row = frame / frameCountW;
    int col = frame % frameCountW;

    int x = col * frameW;
    int y = row * frameH;

    // Garante que o clip nao saia dos limites da imagem original.
    x = std::min(x, width - frameW);
    y = std::min(y, height - frameH);

    SetClip(x, y, frameW, frameH);
}

void Sprite::SetFrameCount(int frameCountW, int frameCountH) {
    this->frameCountW = frameCountW;
    this->frameCountH = frameCountH;
}
