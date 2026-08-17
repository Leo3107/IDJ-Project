#include <TileMap.h>
#include <string.h>
#include <Sprite.h>

TileMap::TileMap(GameObject& associated, std::string file, TileSet* tileSet) : Component(associated), tileSet(tileSet) {
    Load(file);
    tiedTileSet = tileSet;
}

void TileMap::Load(std::string file){
    
}

void TileMap::SetTileSet(TileSet* tileSet){
    this->tileSet.reset(tileSet);

}

int& TileMap::At(int x, int y, int z){
    return tileMatrix[x + y * mapWidth + z * mapWidth * mapHeigth];
}

void TileMap::RenderLayer(int layer){
    for(int i = 0; i < mapWidth; i++){
        for(int j = 0; j < mapHeigth; j++){
            int tileIndex = At(i, j, layer);
            if(tileIndex != -1){
                tileSet->RenderTile(tileIndex, associated.box.x + i * tileSet->GetTileWidth(), associated.box.y + j * tileSet->GetTileHeight());
            }
        }
    }
}

void TileMap::Render(){
    for(int i = 0; i < mapDepth; i++){
        RenderLayer(i);
    }
}

int TileMap::GetWidth(){
    return mapWidth;
}

int TileMap::GetHeigth(){
    return mapHeigth;
}

int TileMap::GetDepth(){
    return mapDepth;
}