#include "Gun.h"
#include "GameObject.h"
#include "SpriteRenderer.h"
#include "Animator.h"
#include "Animation.h"
#include "Bullet.h"
#include "Character.h"
#include "Game.h"
#include "State.h"

static const float RAD_TO_DEG = 57.29577951308232f;

static const float STATE1_TIME = 0.2f;
static const float STATE2_TIME = 0.75f;
static const float STATE3_TIME = 0.2f;
static const float GUN_OFFSET = 40.0f;

static const int PELLET_COUNT = 3;
static const float PELLET_SPREAD = 0.12f;
// Menor que o de uma bala unica, ja que de perto os tres projeteis acertam.
static const int PELLET_DAMAGE = 12;

Gun::Gun(GameObject& associated, std::weak_ptr<GameObject> character)
    : Component(associated), shotSound("recursos/audio/Range.wav"), reloadSound("recursos/audio/PumpAction.mp3"), character(character) {
    cooldownState = 0;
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
    if (character.expired()) {
        associated.RequestDelete();
        return;
    }

    GameObject* characterObject = character.lock().get();
    Vec2 characterCenter = characterObject->box.Center();
    Vec2 direction = Vec2(1, 0).Rotated(angle);
    Vec2 muzzleOffset = direction * GUN_OFFSET;

    associated.box.x = characterCenter.x - associated.box.w / 2 + muzzleOffset.x;
    associated.box.y = characterCenter.y - associated.box.h / 2 + muzzleOffset.y;
    associated.angleDeg = angle * RAD_TO_DEG;

    SpriteRenderer* spriteRenderer = associated.GetComponent<SpriteRenderer>();
    if (spriteRenderer != nullptr) {
        spriteRenderer->SetFlip(direction.x < 0 ? SDL_FLIP_VERTICAL : SDL_FLIP_NONE);
    }

    cdTimer.Update(dt);

    if (cooldownState == 1 && cdTimer.Get() > STATE1_TIME) {
        cooldownState = 2;
        cdTimer.Restart();
        reloadSound.Play(1);

        Animator* animator = associated.GetComponent<Animator>();
        if (animator != nullptr) {
            animator->SetAnimation("reloading");
        }
    } else if (cooldownState == 2 && cdTimer.Get() > STATE2_TIME) {
        cooldownState = 3;
        cdTimer.Restart();
    } else if (cooldownState == 3 && cdTimer.Get() > STATE3_TIME) {
        cooldownState = 0;
        cdTimer.Restart();

        Animator* animator = associated.GetComponent<Animator>();
        if (animator != nullptr) {
            animator->SetAnimation("idle");
        }
    }
}

void Gun::Render() {
}

void Gun::Shoot(Vec2 target) {
    if (cooldownState != 0 || character.expired()) {
        return;
    }

    Vec2 gunCenter = associated.box.Center();
    Vec2 direction = target - gunCenter;
    angle = direction.Angle();
    associated.angleDeg = angle * RAD_TO_DEG;

    shotSound.Play(1);
    cooldownState = 1;
    cdTimer.Restart();

    // Tiros de NPCs miram o jogador; tiros do jogador miram todos os outros.
    GameObject* owner = character.lock().get();
    bool targetsPlayer = owner == nullptr || owner->GetComponent<Character>() != Character::player;

    // Shotgun: o projetil central vai na mira e os demais abrem em leque.
    for (int i = 0; i < PELLET_COUNT; i++) {
        float pelletAngle = angle + (i - PELLET_COUNT / 2) * PELLET_SPREAD;

        GameObject* bulletObject = new GameObject();

        Bullet* bullet = new Bullet(*bulletObject, pelletAngle, 600, PELLET_DAMAGE, 900, targetsPlayer);
        bulletObject->AddComponent(bullet);
        bulletObject->box.x = gunCenter.x - bulletObject->box.w / 2;
        bulletObject->box.y = gunCenter.y - bulletObject->box.h / 2;

        Game::GetInstance().GetCurrentState().AddObject(bulletObject);
    }
}
