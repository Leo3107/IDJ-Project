#include <TileSet.h>
#include <string.h>
#include <Sprite.h>

TileSet::TileSet(int tileWidth, int tileHeigth, std::string file){
    Sprite::Open(file)
}

void TileSet::RenderTile(unsigned index, float x, float y){
    if((x >= 0) && (x <= spritex) && (y >= 0) && (y <= spritey)){

    }

}

int TileSet::GetTileWidth(){
    return tileWidth;
}

int TileSet::GetTileHeigth(){
    return tileHeigth
}