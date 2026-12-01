#pragma once

#include <string>
#include <map>

#define INCLUDE_SDL
#include "SDL_include.h"

// Forward declaration (mesmo padrao usado em Music.h): evita incluir o
// SDL_mixer.h inteiro so por causa do tipo de retorno.
typedef struct MIX_Audio MIX_Audio;
typedef struct TTF_Font TTF_Font;

class Resources {
public:
    static SDL_Texture* GetImage(std::string file);
    static void ClearImages();

    static MIX_Audio* GetMusic(std::string file);
    static void ClearMusics();

    static MIX_Audio* GetSound(std::string file);
    static void ClearSounds();

    static TTF_Font* GetFont(std::string fontFile, int fontSize);
    static void ClearFonts();

private:
    static std::map<std::string, SDL_Texture*> imageTable;
    static std::map<std::string, MIX_Audio*> musicTable;
    static std::map<std::string, MIX_Audio*> soundTable;
    static std::map<std::string, TTF_Font*> fontTable;
};
