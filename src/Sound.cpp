#define INCLUDE_SDL
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"

#include "Sound.h"
#include "Game.h"
#include "Resources.h"

Sound::Sound() {
    chunk = nullptr;
    track = nullptr;
}

Sound::Sound(std::string file) : Sound() {
    Open(file);
}

Sound::~Sound() {
    Stop();

    if (track != nullptr) {
        MIX_DestroyTrack(track);
        track = nullptr;
    }
}

void Sound::Open(std::string file) {
    chunk = Resources::GetSound(file);
    if (chunk == nullptr) {
        return;
    }

    MIX_Mixer* mixer = Game::GetInstance().GetMixer();

    if (track == nullptr) {
        track = MIX_CreateTrack(mixer);
        if (track == nullptr) {
            return;
        }
    }

    MIX_SetTrackAudio(track, chunk.get());
}

void Sound::Play(int times) {
    if (chunk == nullptr || track == nullptr) {
        return;
    }

    SDL_PropertiesID options = SDL_CreateProperties();
    SDL_SetNumberProperty(options, MIX_PROP_PLAY_LOOPS_NUMBER, times - 1);
    MIX_PlayTrack(track, options);
    SDL_DestroyProperties(options);
}

void Sound::Stop() {
    if (chunk != nullptr && track != nullptr) {
        MIX_StopTrack(track, 0);
    }
}

bool Sound::IsOpen() {
    return chunk != nullptr;
}
