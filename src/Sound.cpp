#include <Sound.h>

Sound::Sound(){
    chunk = nullptr;
}

Sound::Sound(std::string file){
    Sound::Sound();
    Open(file);
}

void Sound::Play(int times = 1){
    if(chunk != nullptr){
        int channel = Mix_PlayChannel(-1, chunk, 1);
    }
}

void Sound::Stop(){
    if(chunk != nullptr){
        Mix_HaltChannel(channel);
    }
}

void Sound::Open(std::string file){

    chunk = Mix_LoadWAV(file.c_str());

}

void Sound::~Sound(){
    if(chunk != nullptr){
        
        Mix_FreeChunk(chunk);
    }
}