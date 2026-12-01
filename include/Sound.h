#pragma once

#include <memory>
#include <string>

typedef struct MIX_Audio MIX_Audio;
typedef struct MIX_Track MIX_Track;

class Sound {
public:
    Sound();
    Sound(std::string file);
    ~Sound();

    void Play(int times = 1);
    void Stop();

    void Open(std::string file);
    bool IsOpen();

private:
    std::shared_ptr<MIX_Audio> chunk;
    // O SDL3_mixer instalado (SDL_mixer 3.0) nao tem mais o conceito de
    // "canal" do SDL2_mixer: cada Sound tem sua propria MIX_Track, que
    // cumpre o mesmo papel (identifica onde aquele som esta tocando).
    MIX_Track* track;
};
