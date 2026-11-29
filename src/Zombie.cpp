#include "Zombie.h"
#include "GameObject.h"
#include "SpriteRenderer.h"
#include "Animator.h"
#include "Animation.h"
#include "Collider.h"
#include "Bullet.h"
#include "Character.h"

static const float ZOMBIE_SPEED = 70.0f;

int Zombie::zombieCount = 0;

Zombie::Zombie(GameObject& associated)
    : Component(associated), deathSound("recursos/audio/Dead.wav"), hitSound("recursos/audio/Hit0.wav") {
    hitpoints = 100;
    hit = false;
    facingLeft = false;

    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, "recursos/img/Enemy.png", 3, 2);
    associated.AddComponent(spriteRenderer);

    Animator* animator = new Animator(associated);
    animator->AddAnimation("walking", Animation(0, 3, 0.15f));
    animator->AddAnimation("walkingLeft", Animation(0, 3, 0.15f, SDL_FLIP_HORIZONTAL));
    animator->AddAnimation("hit", Animation(4, 4, 0));
    animator->AddAnimation("hitLeft", Animation(4, 4, 0, SDL_FLIP_HORIZONTAL));
    animator->AddAnimation("dead", Animation(5, 5, 0));
    associated.AddComponent(animator);

    animator->SetAnimation("walking");

    zombieCount++;
}

Zombie::~Zombie() {
    zombieCount--;
}

void Zombie::Start() {
    associated.AddComponent(new Collider(associated, Vec2(0.5f, 0.7f)));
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

        Collider* collider = associated.GetComponent<Collider>();
        if (collider != nullptr) {
            associated.RemoveComponent(collider);
            delete collider;
        }
    } else {
        hit = true;
        hitTimer.Restart();
        if (animator != nullptr) {
            animator->SetAnimation(facingLeft ? "hitLeft" : "hit");
        }
    }
}

void Zombie::Update(float dt) {
    if (hitpoints <= 0) {
        deathTimer.Update(dt);
        if (deathTimer.Get() > 5.0f) {
            associated.RequestDelete();
        }
        return;
    }

    if (hit) {
        hitTimer.Update(dt);
        if (hitTimer.Get() > 0.5f) {
            hit = false;
        }
    }

    Character* player = Character::player;

    if (player != nullptr && player->IsAlive()) {
        Vec2 toPlayer = player->GetCenter() - associated.box.Center();

        if (toPlayer.Magnitude() > ZOMBIE_SPEED * dt) {
            associated.box += toPlayer.Normalized() * (ZOMBIE_SPEED * dt);
            facingLeft = toPlayer.x < 0;
        }
    }

    Animator* animator = associated.GetComponent<Animator>();
    if (!hit && animator != nullptr) {
        animator->SetAnimation(facingLeft ? "walkingLeft" : "walking");
    }
}

void Zombie::Render() {
}

void Zombie::NotifyCollision(GameObject& other) {
    Bullet* bullet = other.GetComponent<Bullet>();

    if (bullet != nullptr) {
        Damage(bullet->GetDamage());
    }
}

int Zombie::GetCount() {
    return zombieCount;
}
