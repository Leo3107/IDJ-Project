#pragma once

class Resources {
public:

    SDL_Texture* GetImage(std::string file);
    void ClearImages();

    Mix_Music* GetMusic(std::string file);
    void ClearMusics();

    Mix_Chunk* GetSound(std::string file);
    void ClearSounds();

private:

    std::map<std::string, SDL_Texture*> imageTable;
    std::map<std::string, Mix_Music*> musicTable;
    std::map<std::string, Mix_Chunk*> soundTable;


}