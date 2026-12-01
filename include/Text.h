#pragma once

#define INCLUDE_SDL
#include "SDL_include.h"

#include <memory>
#include <string>

#include "Component.h"
#include "Timer.h"

// Forward declaration para nao precisar incluir SDL_ttf.h no header.
typedef struct TTF_Font TTF_Font;

class Text : public Component {
public:
    enum TextStyle {
        SOLID,
        SHADED,
        BLENDED
    };

    // blinkInterval: segundos entre mostrar e esconder o texto (0 = nao pisca).
    Text(GameObject& associated, std::string fontFile, int fontSize, TextStyle style,
         std::string text, SDL_Color color, float blinkInterval = 0);
    ~Text();

    void Update(float dt) override;
    void Render() override;

    void SetText(std::string text);
    void SetColor(SDL_Color color);
    void SetStyle(TextStyle style);
    void SetFontFile(std::string fontFile);
    void SetFontSize(int fontSize);

private:
    void RemakeTexture();

    std::shared_ptr<TTF_Font> font;
    SDL_Texture* texture;

    std::string text;
    TextStyle style;
    std::string fontFile;
    int fontSize;
    SDL_Color color;

    float blinkInterval;
    bool visible;
    Timer blinkTimer;
};
