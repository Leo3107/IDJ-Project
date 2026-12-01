#define INCLUDE_SDL
#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#define INCLUDE_SDL_TTF
#include "SDL_include.h"

#include "Resources.h"
#include "Game.h"

#include <iostream>

std::map<std::string, SDL_Texture*> Resources::imageTable;
std::map<std::string, MIX_Audio*> Resources::musicTable;
std::map<std::string, MIX_Audio*> Resources::soundTable;
std::map<std::string, TTF_Font*> Resources::fontTable;

TTF_Font* Resources::GetFont(std::string fontFile, int fontSize) {
    // A mesma fonte em outro tamanho e outra instancia, entao o tamanho entra na chave.
    std::string key = fontFile + std::to_string(fontSize);

    auto it = fontTable.find(key);
    if (it != fontTable.end()) {
        return it->second;
    }

    TTF_Font* font = TTF_OpenFont(fontFile.c_str(), (float)fontSize);
    if (font == nullptr) {
        std::cerr << "Erro ao carregar fonte \"" << fontFile << "\": " << SDL_GetError() << std::endl;
        return nullptr;
    }

    fontTable.insert({ key, font });
    return font;
}

void Resources::ClearFonts() {
    for (auto& pair : fontTable) {
        TTF_CloseFont(pair.second);
    }

    fontTable.clear();
}

SDL_Texture* Resources::GetImage(std::string file) {
    auto it = imageTable.find(file);
    if (it != imageTable.end()) {
        return it->second;
    }

    SDL_Texture* texture = IMG_LoadTexture(Game::GetInstance().GetRenderer(), file.c_str());
    if (texture == nullptr) {
        std::cerr << "Erro ao carregar imagem \"" << file << "\": " << SDL_GetError() << std::endl;
        return nullptr;
    }

    imageTable.insert({ file, texture });
    return texture;
}

void Resources::ClearImages() {
    for (auto& pair : imageTable) {
        SDL_DestroyTexture(pair.second);
    }

    imageTable.clear();
}

MIX_Audio* Resources::GetMusic(std::string file) {
    auto it = musicTable.find(file);
    if (it != musicTable.end()) {
        return it->second;
    }

    MIX_Mixer* mixer = Game::GetInstance().GetMixer();
    MIX_Audio* music = MIX_LoadAudio(mixer, file.c_str(), false);
    if (music == nullptr) {
        std::cerr << "Erro ao carregar musica \"" << file << "\": " << SDL_GetError() << std::endl;
        return nullptr;
    }

    musicTable.insert({ file, music });
    return music;
}

void Resources::ClearMusics() {
    for (auto& pair : musicTable) {
        MIX_DestroyAudio(pair.second);
    }

    musicTable.clear();
}

MIX_Audio* Resources::GetSound(std::string file) {
    auto it = soundTable.find(file);
    if (it != soundTable.end()) {
        return it->second;
    }

    MIX_Mixer* mixer = Game::GetInstance().GetMixer();
    MIX_Audio* sound = MIX_LoadAudio(mixer, file.c_str(), false);
    if (sound == nullptr) {
        std::cerr << "Erro ao carregar som \"" << file << "\": " << SDL_GetError() << std::endl;
        return nullptr;
    }

    soundTable.insert({ file, sound });
    return sound;
}

void Resources::ClearSounds() {
    for (auto& pair : soundTable) {
        MIX_DestroyAudio(pair.second);
    }

    soundTable.clear();
}
