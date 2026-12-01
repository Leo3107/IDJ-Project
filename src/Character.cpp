#include "Character.h"
#include "GameObject.h"
#include "SpriteRenderer.h"
#include "Animator.h"
#include "Animation.h"
#include "Collider.h"
#include "Bullet.h"
#include "Zombie.h"
#include "Gun.h"
#include "Game.h"
#include "State.h"
#include "Camera.h"

#include <algorithm>

static const int CONTACT_DAMAGE = 10;
static const float CONTACT_COOLDOWN = 1.0f;

// Area em que os personagens podem andar.
static const float MAP_X = 640;
static const float MAP_Y = 512;
static const float MAP_WIDTH = 1280;
static const float MAP_HEIGHT = 1536;

// Aplica o deslocamento em um eixo sem deixar passar dos limites. Quem ja
// esta fora (um NPC que nasceu longe) pode entrar, mas nao se afastar mais.
static float MoveWithinLimits(float position, float delta, float min, float max) {
    float next = position + delta;

    if (delta < 0) {
        next = std::max(next, std::min(position, min));
    } else if (delta > 0) {
        next = std::min(next, std::max(position, max));
    }

    return next;
}

Character* Character::player = nullptr;

Character::Character(GameObject& associated, std::string sprite)
    : Component(associated), hitSound("recursos/audio/Hit1.wav"), deathSound("recursos/audio/Dead.wav") {
    speed = Vec2(0, 0);
    linearSpeed = 200;
    hp = 100;
    contactCooldown = false;

    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, sprite, 3, 4);
    associated.AddComponent(spriteRenderer);

    Animator* animator = new Animator(associated);
    animator->AddAnimation("idle", Animation(0, 0, 0));
    animator->AddAnimation("walking", Animation(0, 5, 0.15f));
    animator->AddAnimation("dead", Animation(10, 11, 0.15f));
    associated.AddComponent(animator);
    animator->SetAnimation("idle");
}

Character::~Character() {
    if (player == this) {
        player = nullptr;
    }
}

void Character::Start() {
    // Criado no Start para atualizar depois dos componentes que movem o objeto.
    associated.AddComponent(new Collider(associated, Vec2(0.5f, 0.7f)));

    GameObject* gunObject = new GameObject();
    std::weak_ptr<GameObject> characterPtr = Game::GetInstance().GetCurrentState().GetObjectPtr(&associated);

    Gun* gunComponent = new Gun(*gunObject, characterPtr);
    gunObject->AddComponent(gunComponent);

    gun = Game::GetInstance().GetCurrentState().AddObject(gunObject);
}

void Character::Update(float dt) {
    speed = Vec2(0, 0);

    while (!taskQueue.empty()) {
        Command task = taskQueue.front();

        if (IsAlive() && task.type == Command::MOVE) {
            speed = task.pos.Normalized() * linearSpeed;
        } else if (IsAlive() && task.type == Command::SHOOT) {
            if (!gun.expired()) {
                Gun* gunComponent = gun.lock()->GetComponent<Gun>();
                if (gunComponent != nullptr) {
                    gunComponent->Shoot(task.pos);
                }
            }
        }

        taskQueue.pop();
    }

    // Os limites valem para a caixa inteira do personagem.
    associated.box.x = MoveWithinLimits(associated.box.x, speed.x * dt,
                                        MAP_X, MAP_X + MAP_WIDTH - associated.box.w);
    associated.box.y = MoveWithinLimits(associated.box.y, speed.y * dt,
                                        MAP_Y, MAP_Y + MAP_HEIGHT - associated.box.h);

    if (contactCooldown) {
        contactTimer.Update(dt);
        if (contactTimer.Get() > CONTACT_COOLDOWN) {
            contactCooldown = false;
        }
    }

    Animator* animator = associated.GetComponent<Animator>();
    SpriteRenderer* spriteRenderer = associated.GetComponent<SpriteRenderer>();

    if (IsAlive()) {
        if (animator != nullptr) {
            animator->SetAnimation((speed.x != 0 || speed.y != 0) ? "walking" : "idle");
        }

        if (speed.x != 0 && spriteRenderer != nullptr) {
            spriteRenderer->SetFlip(speed.x < 0 ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
        }
    } else {
        deathTimer.Update(dt);
        if (deathTimer.Get() > 5.0f) {
            associated.RequestDelete();
        }
    }
}

void Character::Render() {
}

void Character::NotifyCollision(GameObject& other) {
    if (!IsAlive()) {
        return;
    }

    Bullet* bullet = other.GetComponent<Bullet>();

    if (bullet != nullptr) {
        if (bullet->targetsPlayer == (this == player)) {
            TakeDamage(bullet->GetDamage());
        }
    } else if (!contactCooldown && other.GetComponent<Zombie>() != nullptr) {
        contactCooldown = true;
        contactTimer.Restart();
        TakeDamage(CONTACT_DAMAGE);
    }
}

void Character::TakeDamage(int damage) {
    hp -= damage;

    if (IsAlive()) {
        hitSound.Play(1);
        return;
    }

    deathSound.Play(1);
    deathTimer.Restart();

    Animator* animator = associated.GetComponent<Animator>();
    if (animator != nullptr) {
        animator->SetAnimation("dead");
    }

    // A camera nao pode continuar seguindo um objeto que sera deletado.
    if (this == player) {
        Game::GetInstance().GetCamera().Unfollow();
    }

    if (!gun.expired()) {
        gun.lock()->RequestDelete();
    }

    Collider* collider = associated.GetComponent<Collider>();
    if (collider != nullptr) {
        associated.RemoveComponent(collider);
        delete collider;
    }
}

void Character::Issue(Command task) {
    taskQueue.push(task);
}

bool Character::IsAlive() {
    return hp > 0;
}

Vec2 Character::GetCenter() {
    return associated.box.Center();
}

Character::Command::Command(CommandType type, float x, float y) {
    this->type = type;
    pos = Vec2(x, y);
}
