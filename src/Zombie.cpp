#include "Zombie.h"
#include "GameObject.h"
#include "SpriteRenderer.h"
#include "Animator.h"
#include "Animation.h"
#include "InputManager.h"

Zombie::Zombie(GameObject& associated) : Component(associated), deathSound("recursos/audio/Dead.wav") : Component(associated), hitSound("recursos/audio/Hit.wav") {
    hitpoints = 100;

    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, "recursos/img/Enemy.png", 3, 2);
    associated.AddComponent(spriteRenderer);

    Animator* animator = new Animator(associated);
    animator->AddAnimation("walking", Animation(0, 3, 10));
    animator->AddAnimation("dead", Animation(5, 5, 0));
    associated.AddComponent(animator);

    animator->SetAnimation("walking");
}

void Zombie::Damage(int damage) {
    // Sem essa guarda, Update chamaria Damage(1) todo frame mesmo depois de
    // morto, tocando deathSound repetidamente para sempre.
    if (hitpoints <= 0) {
        return;
    }

    hitSound.Play(1);

    hitpoints -= damage;

    if (hitpoints <= 0) {
        Animator* animator = associated.GetComponent<Animator>();
        if (animator != nullptr) {
            animator->SetAnimation("dead");
        }
        deathSound.Play(1);
    }
}

void Zombie::Update(float dt) {

    if(InputManager::MousePress(SDL_BUTTON_LEFT) && associated.box.Contains(Vec2(InputManager::GetMouseX(), InputManager::GetMouseY()))) {
        Damage(50);
    }

    (void)dt;
    Damage(1);
    
}

void Zombie::Render() {
}
