#include "TileMap.h"
#include "GameObject.h"
#include "Game.h"
#include "Camera.h"

#include <fstream>
#include <iostream>

TileMap::TileMap(GameObject& associated, std::string file, TileSet* tileSet) : Component(associated), tileSet(tileSet) {
    Load(file);
}

void TileMap::Load(std::string file) {
    tileMatrix.clear();

    std::ifstream mapFile(file);
    if (!mapFile.is_open()) {
        std::cerr << "Erro ao carregar mapa \"" << file << "\"" << std::endl;
        return;
    }

    std::vector<int> numbers;
    std::string token;
    while (std::getline(mapFile, token, ',')) {
        numbers.push_back(std::stoi(token));
    }

    mapWidth = numbers[0];
    mapHeight = numbers[1];
    mapDepth = numbers[2];

    for (size_t i = 3; i < numbers.size(); i++) {
        tileMatrix.push_back(numbers[i]);
    }
}

void TileMap::SetTileSet(TileSet* tileSet) {
    this->tileSet.reset(tileSet);
}

int& TileMap::At(int x, int y, int z) {
    return tileMatrix[x + y * mapWidth + z * mapWidth * mapHeight];
}

void TileMap::Update(float dt) {
    (void)dt;
}

void TileMap::Render() {
    for (int layer = 0; layer < mapDepth; layer++) {
        RenderLayer(layer);
    }
}

void TileMap::RenderLayer(int layer) {
    float factor = (layer + 1.0f) / mapDepth;
    Vec2 camPos = Game::GetInstance().GetCamera().pos;
    Vec2 parallax = camPos * (1.0f - factor);

    for (int i = 0; i < mapWidth; i++) {
        for (int j = 0; j < mapHeight; j++) {
            int tileIndex = At(i, j, layer);
            if (tileIndex != -1) {
                tileSet->RenderTile(tileIndex,
                    associated.box.x + i * tileSet->GetTileWidth() + parallax.x,
                    associated.box.y + j * tileSet->GetTileHeight() + parallax.y);
            }
        }
    }
}

int TileMap::GetWidth() {
    return mapWidth;
}

int TileMap::GetHeight() {
    return mapHeight;
}

int TileMap::GetDepth() {
    return mapDepth;
}
