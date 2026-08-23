#include "Zombie.h"
#include "GameObject.h"
#include "SpriteRenderer.h"
#include "Animator.h"
#include "Animation.h"
#include "InputManager.h"
#include "Game.h"
#include "Camera.h"

Zombie::Zombie(GameObject& associated)
    : Component(associated), deathSound("recursos/audio/Dead.wav"), hitSound("recursos/audio/Hit0.wav") {
    hitpoints = 100;
    hit = false;

    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, "recursos/img/Enemy.png", 3, 2);
    associated.AddComponent(spriteRenderer);

    Animator* animator = new Animator(associated);
    animator->AddAnimation("walking", Animation(0, 3, 0.15f));
    animator->AddAnimation("hit", Animation(4, 4, 0));
    animator->AddAnimation("dead", Animation(5, 5, 0));
    associated.AddComponent(animator);

    animator->SetAnimation("walking");

    Collider* collider = new Collider(associated, Vec2(0.5f, 0.5f), Vec2(0, 0));
    associated.AddComponent(collider);
}

void Zombie::Damage(int damage) {
    if (hitpoints <= 0) {
        return;
    }

    hitSound.Play(1);

    hitpoints -= damage;

    Animator* animator = associated.GetComponent<Animator>();

    if (hitpoints <= 0) {
        if (animator != nullptr) {
            animator->SetAnimation("dead");
        }
        deathSound.Play(1);
        deathTimer.Restart();
    } else {
        hit = true;
        hitTimer.Restart();
        if (animator != nullptr) {
            animator->SetAnimation("hit");
        }
    }
}

void Zombie::Update(float dt) {
    hitTimer.Update(dt);
    deathTimer.Update(dt);

    if (hit && hitpoints > 0 && hitTimer.Get() > 0.5f) {
        hit = false;
        Animator* animator = associated.GetComponent<Animator>();
        if (animator != nullptr) {
            animator->SetAnimation("walking");
        }
    }

    if (hitpoints <= 0 && deathTimer.Get() > 5.0f) {
        associated.RequestDelete();
        return;
    }

    InputManager& input = InputManager::GetInstance();
    if (input.MousePress(LEFT_MOUSE_BUTTON)) {
        Vec2 camPos = Game::GetInstance().GetCamera().pos;
        Vec2 mouseWorldPos(input.GetMouseX() + camPos.x, input.GetMouseY() + camPos.y);

        if (associated.box.Contains(mouseWorldPos)) {
            Damage(45);
        }
    }
}

void Zombie::Render() {
}
