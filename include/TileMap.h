#pragma once

#include <Component.h>

class TileMap : public Component{
public:

    TileMap(GameObject& associated, std::string file, TileSet* tileSet);
    
    void Load(std::string file);
    void SetTileSet(TileSet* tileSet);
    int& At(int x, int y, int z = 0);
    void Render();
    void RenderLayer(int layer);

    int GetWidth();
    int GetHeigth();
    int GetDepth();

private:

    std::vector<int> tileMatrix;
    std::unique_ptr<TileSet> tileSet;
    int mapWidth;
    int mapHeigth;
    int mapDepth;

};