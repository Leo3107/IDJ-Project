#include "Character.h"
#include "GameObject.h"
#include "SpriteRenderer.h"
#include "Animator.h"
#include "Animation.h"
#include "Gun.h"

Character::Character(GameObject& associated, std::string sprite) : Component(associated) {
    linearSpeed = 100;
    speed = Vec2(0, 0);
    hp = 100;
    deathTimer.Restart();

    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, "recursos/img/Player.png", 3, 4);
    associated.AddComponent(spriteRenderer);

    Animator* animator = new Animator(associated);
    animator->AddAnimation("walking", Animation(0, 5, 0.15f));
    animator->AddAnimation("hit", Animation(6, 9, 0.15f));
    animator->AddAnimation("dead", Animation(10, 11, 0.15f));
    associated.AddComponent(animator);

    animator->SetAnimation("idle");
}

Gun::Gun(GameObject& associated, std::weak_ptr<GameObject> character) : Component(associated), character(character), shotSound("recursos/audio/Range.wav"), reloadSound("recursos/audio/PumpAction.mp3") {
    cooldownState = 0;
    cdTimer.Restart();
    angle = 0;

    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, "recursos/img/Gun.png", 3, 2);
    associated.AddComponent(spriteRenderer);

    Animator* animator = new Animator(associated);
    animator->AddAnimation("idle", Animation(0, 0, 0));
    animator->AddAnimation("reloading", Animation(1, 5, 0.15f));
    associated.AddComponent(animator);
    animator->SetAnimation("idle");
}

Characther::~Character() {

}

Character::Start(){
    
}