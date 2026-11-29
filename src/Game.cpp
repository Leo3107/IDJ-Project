#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"

#include "Game.h"
#include "State.h"
#include "Resources.h"
#include "InputManager.h"

#include <iostream>
#include <cstdlib>
#include <ctime>
//SDL3 changes
Game* Game::instance = nullptr;

Game& Game::GetInstance(std::string title, int width, int height) {
    if (instance == nullptr) {
        instance = new Game(title, width, height);
    }
    return *instance;
}

Game::Game(std::string title, int width, int height) {
    if (instance != nullptr) {
        std::cerr << "Erro: ja existe uma instancia de Game em execucao." << std::endl;
        exit(1);
    }
    instance = this;
    srand((unsigned)time(NULL));

    // SDL3 mudou coisas do SDL versão 2 que era usado, pode ser feito assim agora
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
        std::cerr << "Erro ao inicializar a SDL: " << SDL_GetError() << std::endl;
        exit(1);
    }


    if (!MIX_Init()) {
        std::cerr << "Erro ao inicializar o SDL_mixer: " << SDL_GetError() << std::endl;
        exit(1);
    }

    mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
    if (mixer == nullptr) {
        std::cerr << "Erro ao abrir o dispositivo de audio: " << SDL_GetError() << std::endl;
        exit(1);
    }

    window = SDL_CreateWindow(title.c_str(), width, height, 0);
    if (window == nullptr) {
        std::cerr << "Erro ao criar a janela: " << SDL_GetError() << std::endl;
        exit(1);
    }
    SDL_SetWindowPosition(window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);

    renderer = SDL_CreateRenderer(window, nullptr);
    if (renderer == nullptr) {
        std::cerr << "Erro ao criar o renderizador: " << SDL_GetError() << std::endl;
        exit(1);
    }

    state = new State();

    frameStart = (int)SDL_GetTicks();
    dt = 0;
}

Game::~Game() {
    delete state;

    if (mixer != nullptr) {
        MIX_DestroyMixer(mixer);
    }
    MIX_Quit();

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();
}

void Game::Run() {
    state->Start();

    while (!state->QuitRequested()) {
        CalculateDeltaTime();
        InputManager::GetInstance().Update();
        state->Update(dt);

        SDL_RenderClear(renderer);
        state->Render();
        SDL_RenderPresent(renderer);

        SDL_Delay(33);
    }

    Resources::ClearImages();
    Resources::ClearMusics();
    Resources::ClearSounds();
}

SDL_Renderer* Game::GetRenderer() {
    return renderer;
}

MIX_Mixer* Game::GetMixer() {
    return mixer;
}

State& Game::GetState() {
    return *state;
}

float Game::GetDeltaTime() {
    return dt;
}

Camera& Game::GetCamera() {
    return camera;
}

void Game::CalculateDeltaTime(){
    int now = (int)SDL_GetTicks();
    dt = (now - frameStart) / 1000.0f;
    frameStart = now;
}