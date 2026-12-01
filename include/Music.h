#pragma once

#include <memory>
#include <string>

// Forward declarations para nao precisar incluir SDL_mixer.h no header
// (mesmo padrao usado no resto do projeto: headers so dependem de SDL.h).
typedef struct MIX_Audio MIX_Audio;
typedef struct MIX_Track MIX_Track;

class Music {
public:
    Music();
    Music(std::string file);
    ~Music();

    void Play(int times = -1);
    void Stop(int msToStop = 1500);

    void Open(std::string file);
    bool IsOpen();

private:
    std::shared_ptr<MIX_Audio> music;

    MIX_Track* track;
};
