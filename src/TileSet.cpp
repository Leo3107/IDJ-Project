#include "TileSet.h"

TileSet::TileSet(int tileWidth, int tileHeight, std::string file) {
    this->tileWidth = tileWidth;
    this->tileHeight = tileHeight;
    tileCount = 0;

    tileSet.Open(file);

    if (tileSet.IsOpen()) {
        int columns = tileSet.GetWidth() / tileWidth;
        int rows = tileSet.GetHeight() / tileHeight;

        tileSet.SetFrameCount(columns, rows);
        tileCount = columns * rows;
    }
}

void TileSet::RenderTile(unsigned index, float x, float y) {
    if ((int)index >= 0 && (int)index < tileCount) {
        tileSet.SetFrame((int)index);
        tileSet.Render((int)x, (int)y, tileWidth, tileHeight);
    }
}

int TileSet::GetTileWidth() {
    return tileWidth;
}

int TileSet::GetTileHeight() {
    return tileHeight;
}
