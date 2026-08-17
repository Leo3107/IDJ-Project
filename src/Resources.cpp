#define INCLUDE_SDL
#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"

#include "Resources.h"
#include "Game.h"

#include <iostream>

std::map<std::string, SDL_Texture*> Resources::imageTable;
std::map<std::string, MIX_Audio*> Resources::musicTable;
std::map<std::string, MIX_Audio*> Resources::soundTable;

SDL_Texture* Resources::GetImage(std::string file) {
    for (auto& pair : imageTable) {
        if (pair.first == file) {
        return pair.second;
        }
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

Mix_Music* Resources::GetMusic(std::string file) {
    for (auto& pair : musicTable) {
        if(pair.first == file){
        return pair.second;
    }
}

 MIX_Mixer* mixer = Game::GetInstance().GetMixer();

    music = MIX_LoadAudio(mixer, file.c_str(), false);
    if (music == nullptr) {
        std::cerr << "Erro ao carregar musica \"" << file << "\": " << SDL_GetError() << std::endl;
        return nullptr;
    }

    if (track == nullptr) {
        track = MIX_CreateTrack(mixer);
        if (track == nullptr) {
            std::cerr << "Erro ao criar track de audio: " << SDL_GetError() << std::endl;
            return  nullptr;
        }
    }

    MIX_SetTrackAudio(track, music);

    musicTable.insert({ file, music });
    return music;
    
}

void Resources::ClearMusics() {
    for (auto& pair : musicTable) {
        SDL_DestroyTexture(pair.second);
    }

    musicTable.clear();
}

Mix_Chunk* Resources::GetSound(std::string file) {
    for (auto& pair : soundTable) {
        if(pair.first == file){
        return pair.second;
    }

    chunk = Mix_LoadWAV(file.c_str());

     if (chunk == nullptr) {
        std::cerr << "Erro ao carregar som \"" << file << "\": " << SDL_GetError() << std::endl;
        return nullptr;
    }

    soundTable.insert({ file, chunk });
    return chunk;
}
    
}

void Resources::ClearSounds() {
    for (auto& pair : soundTable) {
        SDL_DestroyTexture(pair.second);
    }

    soundTable.clear();
}
