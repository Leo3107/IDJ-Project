#include "Zombie.h"
#include "GameObject.h"
#include "SpriteRenderer.h"

SpriteRenderer::SpriteRenderer();
Zombie::Damage(int damage){
    hitpoints -= damage;
    if(hitpoints <= 0){
        SpriteRenderer::SetSprite(5);
    }
}

Zombie::Update(float dt){
    Zombie::Damage(1);
}

Zombie::Render(){
    
}
