#pragma once

#include <string>
#include <memory>
#include <unordered_map>

#define INCLUDE_SDL
#include "SDL_include.h"

// Forward declaration (mesmo padrao usado em Music.h): evita incluir o
// SDL_mixer.h inteiro so por causa do tipo de retorno.
typedef struct MIX_Audio MIX_Audio;
typedef struct TTF_Font TTF_Font;

class Resources {
public:
    static std::shared_ptr<SDL_Texture> GetImage(std::string file);
    static void ClearImages();

    static std::shared_ptr<MIX_Audio> GetMusic(std::string file);
    static void ClearMusics();

    static std::shared_ptr<MIX_Audio> GetSound(std::string file);
    static void ClearSounds();

    static std::shared_ptr<TTF_Font> GetFont(std::string fontFile, int fontSize);
    static void ClearFonts();

private:
    static std::unordered_map<std::string, std::shared_ptr<SDL_Texture>> imageTable;
    static std::unordered_map<std::string, std::shared_ptr<MIX_Audio>> musicTable;
    static std::unordered_map<std::string, std::shared_ptr<MIX_Audio>> soundTable;
    static std::unordered_map<std::string, std::shared_ptr<TTF_Font>> fontTable;
};
