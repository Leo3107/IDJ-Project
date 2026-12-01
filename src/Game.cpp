#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#define INCLUDE_SDL_TTF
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

    // No SDL3_ttf o TTF_Init retorna true quando da certo.
    if (!TTF_Init()) {
        std::cerr << "Erro ao inicializar o SDL_ttf: " << SDL_GetError() << std::endl;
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

    storedState = nullptr;

    frameStart = (int)SDL_GetTicks();
    dt = 0;
}

Game::~Game() {
    if (storedState != nullptr) {
        delete storedState;
        storedState = nullptr;
    }

    while (!stateStack.empty()) {
        stateStack.pop();
    }

    Resources::ClearImages();
    Resources::ClearMusics();
    Resources::ClearSounds();
    Resources::ClearFonts();

    TTF_Quit();

    if (mixer != nullptr) {
        MIX_DestroyMixer(mixer);
    }
    MIX_Quit();

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();
}

void Game::Push(State* state) {
    // Um segundo Push no mesmo quadro substitui o anterior.
    delete storedState;
    storedState = state;
}

void Game::PushStoredState() {
    stateStack.emplace(storedState);
    storedState = nullptr;
    stateStack.top()->Start();

    // O tempo gasto carregando o estado nao deve contar no proximo dt.
    frameStart = (int)SDL_GetTicks();
}

void Game::Run() {
    if (storedState == nullptr) {
        return;
    }
    PushStoredState();

    while (!stateStack.empty() && !stateStack.top()->QuitRequested()) {
        // A ordem importa: primeiro desempilha, depois empilha o novo estado.
        if (stateStack.top()->PopRequested()) {
            stateStack.pop();

            // O estado que saiu soltou suas copias dos recursos: libera os que
            // ninguem mais usa. Os do estado que sera empilhado ainda nao foram
            // pedidos, e os do estado que continua na pilha seguem referenciados.
            Resources::ClearImages();
            Resources::ClearMusics();
            Resources::ClearSounds();
            Resources::ClearFonts();

            if (!stateStack.empty()) {
                stateStack.top()->Resume();
            }
        }

        if (storedState != nullptr) {
            if (!stateStack.empty()) {
                stateStack.top()->Pause();
            }
            PushStoredState();
        }

        if (stateStack.empty()) {
            break;
        }

        CalculateDeltaTime();
        InputManager::GetInstance().Update();
        stateStack.top()->Update(dt);

        SDL_RenderClear(renderer);
        stateStack.top()->Render();
        SDL_RenderPresent(renderer);

        SDL_Delay(33);
    }

    // Os estados sao destruidos antes dos recursos que eles usam.
    while (!stateStack.empty()) {
        stateStack.pop();
    }

    Resources::ClearImages();
    Resources::ClearMusics();
    Resources::ClearSounds();
    Resources::ClearFonts();
}

SDL_Renderer* Game::GetRenderer() {
    return renderer;
}

MIX_Mixer* Game::GetMixer() {
    return mixer;
}

State& Game::GetCurrentState() {
    return *stateStack.top();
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