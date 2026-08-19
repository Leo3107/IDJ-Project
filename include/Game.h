#pragma once

#define INCLUDE_SDL
#include "SDL_include.h"

#include <string>

#include "Camera.h"

class State;

// Forward declaration para nao precisar incluir SDL_mixer.h no header
// (o enunciado original nao previa esse membro, mas o SDL3_mixer instalado
// exige um MIX_Mixer para carregar/tocar qualquer audio).
typedef struct MIX_Mixer MIX_Mixer;

class Game {
public:
    ~Game();

    void Run();

    SDL_Renderer* GetRenderer();
    MIX_Mixer* GetMixer();
    State& GetState();
    float GetDeltaTime();
    Camera& GetCamera();

    // Parametros so importam na primeira chamada (quando a instancia e
    // criada). Chamadas seguintes ignoram os argumentos e so retornam a
    // instancia ja existente.
    static Game& GetInstance(std::string title = "", int width = 0, int height = 0);

private:
    Game(std::string title, int width, int height);
    void CalculateDeltaTime();

    static Game* instance;

    SDL_Window* window;
    SDL_Renderer* renderer;
    MIX_Mixer* mixer;
    State* state;
    Camera camera;
    int frameStart;
    float dt;
};
