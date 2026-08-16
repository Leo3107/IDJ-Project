#define INCLUDE_SDL
#define INCLUDE_SDL_IMAGE
#include "SDL_include.h"

#include "Sprite.h"
#include "Game.h"

#include <iostream>

Sprite::Sprite() {
    texture = nullptr;
    width = 0;
    height = 0;
}

Sprite::Sprite(std::string file) {
    texture = nullptr;
    width = 0;
    height = 0;
    Open(file);
}

Sprite::~Sprite() {
    if (texture != nullptr) {
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }
}

void Sprite::Open(std::string file) {
    if (texture != nullptr) {
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }

    texture = IMG_LoadTexture(Game::GetInstance().GetRenderer(), file.c_str());
    if (texture == nullptr) {
        std::cerr << "Erro ao carregar imagem \"" << file << "\": " << SDL_GetError() << std::endl;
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

void Sprite::Render(int x, int y) {
    if (texture == nullptr) {
        return;
    }

    SDL_FRect srcRect{ (float)clipRect.x, (float)clipRect.y, (float)clipRect.w, (float)clipRect.h };
    SDL_FRect dstRect{ (float)x, (float)y, (float)clipRect.w, (float)clipRect.h };

    SDL_RenderTexture(Game::GetInstance().GetRenderer(), texture, &srcRect, &dstRect);
}

int Sprite::GetWidth() {
    return width;
}

int Sprite::GetHeight() {
    return height;
}

bool Sprite::IsOpen() {
    return texture != nullptr;
}

void Sprite::SetFrame(int frame){

}

void Sprite::SetFrameCount(int frameCountW, int frameCountH){
    
}