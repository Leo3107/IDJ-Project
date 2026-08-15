#define INCLUDE_SDL
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"

#include "Music.h"
#include "Game.h"

#include <iostream>

Music::Music() {
    music = nullptr;
    track = nullptr;
}

Music::Music(std::string file) {
    music = nullptr;
    track = nullptr;
    Open(file);
}

Music::~Music() {
    Stop(0);

    if (music != nullptr) {
        MIX_DestroyAudio(music);
        music = nullptr;
    }
    if (track != nullptr) {
        MIX_DestroyTrack(track);
        track = nullptr;
    }
}

void Music::Open(std::string file) {
    if (music != nullptr) {
        MIX_DestroyAudio(music);
        music = nullptr;
    }

    MIX_Mixer* mixer = Game::GetInstance().GetMixer();

    music = MIX_LoadAudio(mixer, file.c_str(), false);
    if (music == nullptr) {
        std::cerr << "Erro ao carregar musica \"" << file << "\": " << SDL_GetError() << std::endl;
        return;
    }

    if (track == nullptr) {
        track = MIX_CreateTrack(mixer);
        if (track == nullptr) {
            std::cerr << "Erro ao criar track de audio: " << SDL_GetError() << std::endl;
            return;
        }
    }

    MIX_SetTrackAudio(track, music);
}

void Music::Play(int times) {
    if (music == nullptr || track == nullptr) {
        return;
    }

    SDL_PropertiesID options = SDL_CreateProperties();
    SDL_SetNumberProperty(options, MIX_PROP_PLAY_LOOPS_NUMBER, times);
    MIX_PlayTrack(track, options);
    SDL_DestroyProperties(options);
}

void Music::Stop(int msToStop) {
    if (track == nullptr) {
        return;
    }

    Sint64 frames = MIX_TrackMSToFrames(track, msToStop);
    MIX_StopTrack(track, frames);
}

bool Music::IsOpen() {
    return music != nullptr;
}
