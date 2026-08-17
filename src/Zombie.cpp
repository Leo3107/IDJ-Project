#include "Zombie.h"
#include "GameObject.h"
#include "SpriteRenderer.h"
#include "Animator.h"
#include "Animation.h"
#include <Sound.h>

Zombie::Zombie(GameObject& associated) : Component(associated) {
    hitpoints = 100;

    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, "recursos/img/Enemy.png", 3, 2);
    associated.AddComponent(spriteRenderer);

    Animator* animator = new Animator(associated);
    animator->AddAnimation("walking", Animation(0, 3, 10));
    animator->AddAnimation("dead", Animation(5, 5, 0));
    associated.AddComponent(animator);

    animator->SetAnimation("walking");

    Sound* deadSound = new Sound("Recursos/audio/Dead.wav");
}

void Zombie::Damage(int damage) {
    hitpoints -= damage;

    if (hitpoints <= 0) {
        Animator* animator = associated.GetComponent<Animator>();
        if (animator != nullptr) {
            animator->SetAnimation("dead");
        }
        deadSound->Play(1);
    }
}

void Zombie::Update(float dt) {
    (void)dt;
    Damage(1);
}

void Zombie::Render() {
}

