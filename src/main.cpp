#include "Game.h"
#include "StageState.h"

int main(int argc, char** argv) {
    (void)argc;
    (void)argv;

    Game& game = Game::GetInstance("LEONARDO MILEO MOREIRA KRAUSS GUIMARAES - 241032690", 1200, 900);
    game.Push(new StageState());
    game.Run();

    return 0;
}
