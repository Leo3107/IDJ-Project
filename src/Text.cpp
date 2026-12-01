#define INCLUDE_SDL
#define INCLUDE_SDL_TTF
#include "SDL_include.h"

#include "Text.h"
#include "GameObject.h"
#include "Resources.h"
#include "Game.h"
#include "Camera.h"

#include <iostream>

Text::Text(GameObject& associated, std::string fontFile, int fontSize, TextStyle style,
           std::string text, SDL_Color color, float blinkInterval)
    : Component(associated), font(nullptr), texture(nullptr), text(text), style(style),
      fontFile(fontFile), fontSize(fontSize), color(color), blinkInterval(blinkInterval), visible(true) {
    RemakeTexture();
}

Text::~Text() {
    if (texture != nullptr) {
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }
}

void Text::Update(float dt) {
    if (blinkInterval <= 0) {
        return;
    }

    blinkTimer.Update(dt);
    if (blinkTimer.Get() >= blinkInterval) {
        visible = !visible;
        blinkTimer.Restart();
    }
}

void Text::Render() {
    if (texture == nullptr || !visible) {
        return;
    }

    Vec2 camPos = Game::GetInstance().GetCamera().pos;

    SDL_FRect clipRect{ 0, 0, associated.box.w, associated.box.h };
    SDL_FRect dstRect{ associated.box.x - camPos.x, associated.box.y - camPos.y, clipRect.w, clipRect.h };

    SDL_RenderTextureRotated(Game::GetInstance().GetRenderer(), texture, &clipRect, &dstRect,
                             associated.angleDeg, nullptr, SDL_FLIP_NONE);
}

void Text::SetText(std::string text) {
    this->text = text;
    RemakeTexture();
}

void Text::SetColor(SDL_Color color) {
    this->color = color;
    RemakeTexture();
}

void Text::SetStyle(TextStyle style) {
    this->style = style;
    RemakeTexture();
}

void Text::SetFontFile(std::string fontFile) {
    this->fontFile = fontFile;
    RemakeTexture();
}

void Text::SetFontSize(int fontSize) {
    this->fontSize = fontSize;
    RemakeTexture();
}

void Text::RemakeTexture() {
    if (texture != nullptr) {
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }

    font = Resources::GetFont(fontFile, fontSize);
    if (font == nullptr || text.empty()) {
        return;
    }

    // No SDL3_ttf o terceiro argumento e o tamanho do texto (0 = terminado em '\0').
    SDL_Surface* surface = nullptr;
    if (style == SOLID) {
        surface = TTF_RenderText_Solid(font.get(),text.c_str(), 0, color);
    } else if (style == SHADED) {
        SDL_Color black = { 0, 0, 0, 255 };
        surface = TTF_RenderText_Shaded(font.get(),text.c_str(), 0, color, black);
    } else {
        surface = TTF_RenderText_Blended(font.get(),text.c_str(), 0, color);
    }

    if (surface == nullptr) {
        std::cerr << "Erro ao renderizar o texto \"" << text << "\": " << SDL_GetError() << std::endl;
        return;
    }

    texture = SDL_CreateTextureFromSurface(Game::GetInstance().GetRenderer(), surface);
    if (texture != nullptr) {
        associated.box.w = (float)surface->w;
        associated.box.h = (float)surface->h;
    } else {
        std::cerr << "Erro ao criar a textura do texto: " << SDL_GetError() << std::endl;
    }

    SDL_DestroySurface(surface);
}
