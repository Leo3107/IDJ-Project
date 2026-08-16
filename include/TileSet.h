#pragma once

#include <string.h>
#include <Sprite.h>

class TileSet{
    public:

    TileSet(int tileWidth, int tileHeight, std::string file);

    void RenderTile(unsigned index, float x, float y);

    int GetTileWidth();
    int GetTileHeigth();

    private:

    Sprite tileSet;

    int tileWidth;
    int tileHeigth;
    int tileCount;
};