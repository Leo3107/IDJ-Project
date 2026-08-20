#include "Gun.h"
#include "GameObject.h"
#include "SpriteRenderer.h"
#include "Animator.h"
#include "Animation.h"
#include "InputManager.h"
#include "Character.h"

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

void Gun::Update(float dt) {
    if(character.expired()) {
        associated.RequestDelete();
        return;
    }



}

void Gun::Render() {
  
}

void Gun::Shoot(Vec2 target) {
    if (cooldownState == 0) {
        shotSound.Play(1);
        cooldownState = 1;
        cdTimer.Restart();
    }
    GameObject* bullet = new GameObject();
    Vec2 gunPos = associated.box.Center();
    Vec2 direction = (target - gunPos).Normalize();
    float angle = atan2(direction.y, direction.x);
    bullet->box.x = gunPos.x;
    bullet->box.y = gunPos.y;
    bullet->AddComponent(new Bullet(*bullet, angle, 100, 500));
}