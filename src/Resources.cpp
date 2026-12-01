#define INCLUDE_SDL
#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#define INCLUDE_SDL_TTF
#include "SDL_include.h"

#include "Resources.h"
#include "Game.h"

#include <iostream>

std::unordered_map<std::string, std::shared_ptr<SDL_Texture>> Resources::imageTable;
std::unordered_map<std::string, std::shared_ptr<MIX_Audio>> Resources::musicTable;
std::unordered_map<std::string, std::shared_ptr<MIX_Audio>> Resources::soundTable;
std::unordered_map<std::string, std::shared_ptr<TTF_Font>> Resources::fontTable;

// Remove da tabela as entradas que so a propria tabela ainda referencia
// (contagem de referencias igual a 1). Ao sair da tabela, o shared_ptr chama
// o deleter que foi dado na criacao e libera o recurso da SDL.
template <typename Table>
static void EraseUnused(Table& table) {
    for (auto it = table.begin(); it != table.end();) {
        if (it->second.use_count() == 1) {
            it = table.erase(it);
        } else {
            ++it;
        }
    }
}

std::shared_ptr<TTF_Font> Resources::GetFont(std::string fontFile, int fontSize) {
    // A mesma fonte em outro tamanho e outra instancia, entao o tamanho entra na chave.
    std::string key = fontFile + std::to_string(fontSize);

    auto it = fontTable.find(key);
    if (it != fontTable.end()) {
        return it->second;
    }

    TTF_Font* raw = TTF_OpenFont(fontFile.c_str(), (float)fontSize);
    if (raw == nullptr) {
        std::cerr << "Erro ao carregar fonte \"" << fontFile << "\": " << SDL_GetError() << std::endl;
        return nullptr;
    }

    std::shared_ptr<TTF_Font> font(raw, [](TTF_Font* f) { TTF_CloseFont(f); });
    fontTable.insert({ key, font });
    return font;
}

void Resources::ClearFonts() {
    EraseUnused(fontTable);
}

std::shared_ptr<SDL_Texture> Resources::GetImage(std::string file) {
    auto it = imageTable.find(file);
    if (it != imageTable.end()) {
        return it->second;
    }

    SDL_Texture* raw = IMG_LoadTexture(Game::GetInstance().GetRenderer(), file.c_str());
    if (raw == nullptr) {
        std::cerr << "Erro ao carregar imagem \"" << file << "\": " << SDL_GetError() << std::endl;
        return nullptr;
    }

    std::shared_ptr<SDL_Texture> texture(raw, [](SDL_Texture* t) { SDL_DestroyTexture(t); });
    imageTable.insert({ file, texture });
    return texture;
}

void Resources::ClearImages() {
    EraseUnused(imageTable);
}

std::shared_ptr<MIX_Audio> Resources::GetMusic(std::string file) {
    auto it = musicTable.find(file);
    if (it != musicTable.end()) {
        return it->second;
    }

    MIX_Mixer* mixer = Game::GetInstance().GetMixer();
    MIX_Audio* raw = MIX_LoadAudio(mixer, file.c_str(), false);
    if (raw == nullptr) {
        std::cerr << "Erro ao carregar musica \"" << file << "\": " << SDL_GetError() << std::endl;
        return nullptr;
    }

    std::shared_ptr<MIX_Audio> music(raw, [](MIX_Audio* a) { MIX_DestroyAudio(a); });
    musicTable.insert({ file, music });
    return music;
}

void Resources::ClearMusics() {
    EraseUnused(musicTable);
}

std::shared_ptr<MIX_Audio> Resources::GetSound(std::string file) {
    auto it = soundTable.find(file);
    if (it != soundTable.end()) {
        return it->second;
    }

    MIX_Mixer* mixer = Game::GetInstance().GetMixer();
    MIX_Audio* raw = MIX_LoadAudio(mixer, file.c_str(), false);
    if (raw == nullptr) {
        std::cerr << "Erro ao carregar som \"" << file << "\": " << SDL_GetError() << std::endl;
        return nullptr;
    }

    std::shared_ptr<MIX_Audio> sound(raw, [](MIX_Audio* a) { MIX_DestroyAudio(a); });
    soundTable.insert({ file, sound });
    return sound;
}

void Resources::ClearSounds() {
    EraseUnused(soundTable);
}
