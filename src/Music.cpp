#define INCLUDE_SDL
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"

#include "Music.h"
#include "Game.h"
#include "Resources.h"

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

    // O MIX_Audio e compartilhado: o Resources so o desaloca (em ClearMusics)
    // depois que nenhuma Music o referencia. So a track e propria dessa instancia.
    if (track != nullptr) {
        MIX_DestroyTrack(track);
        track = nullptr;
    }
}

void Music::Open(std::string file) {
    music = Resources::GetMusic(file);
    if (music == nullptr) {
        return;
    }

    MIX_Mixer* mixer = Game::GetInstance().GetMixer();

    if (track == nullptr) {
        track = MIX_CreateTrack(mixer);
        if (track == nullptr) {
            return;
        }
    }

    MIX_SetTrackAudio(track, music.get());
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
