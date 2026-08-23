#include "Character.h"
#include "GameObject.h"
#include "SpriteRenderer.h"
#include "Animator.h"
#include "Animation.h"
#include "Gun.h"
#include "Game.h"
#include "State.h"

Character* Character::player = nullptr;

Character::Character(GameObject& associated, std::string sprite) : Component(associated) {
    speed = Vec2(0, 0);
    linearSpeed = 200;
    hp = 100;

    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, sprite, 3, 4);
    associated.AddComponent(spriteRenderer);

    Animator* animator = new Animator(associated);
    animator->AddAnimation("idle", Animation(0, 0, 0));
    animator->AddAnimation("walking", Animation(0, 5, 0.15f));
    animator->AddAnimation("dead", Animation(10, 11, 0.15f));
    associated.AddComponent(animator);
    animator->SetAnimation("idle");

    if (player == nullptr) {
        player = this;
    }

    Collider* collider = new Collider(associated, Vec2(0.5f, 0.5f), Vec2(0, 0));
    associated.AddComponent(collider);
}

Character::~Character() {
    if (player == this) {
        player = nullptr;
    }
}

void Character::Start() {
    GameObject* gunObject = new GameObject();
    std::weak_ptr<GameObject> characterPtr = Game::GetInstance().GetState().GetObjectPtr(&associated);

    Gun* gunComponent = new Gun(*gunObject, characterPtr);
    gunObject->AddComponent(gunComponent);

    gun = Game::GetInstance().GetState().AddObject(gunObject);
}

void Character::Update(float dt) {
    speed = Vec2(0, 0);

    while (!taskQueue.empty()) {
        Command task = taskQueue.front();

        if (task.type == Command::MOVE) {
            speed = task.pos.Normalized() * linearSpeed;
        } else if (task.type == Command::SHOOT) {
            if (!gun.expired()) {
                Gun* gunComponent = gun.lock()->GetComponent<Gun>();
                if (gunComponent != nullptr) {
                    gunComponent->Shoot(task.pos);
                }
            }
        }

        taskQueue.pop();
    }

    associated.box.x += speed.x * dt;
    associated.box.y += speed.y * dt;

    Animator* animator = associated.GetComponent<Animator>();
    SpriteRenderer* spriteRenderer = associated.GetComponent<SpriteRenderer>();

    if (hp > 0) {
        deathTimer.Restart();

        if (animator != nullptr) {
            animator->SetAnimation((speed.x != 0 || speed.y != 0) ? "walking" : "idle");
        }

        if (speed.x != 0 && spriteRenderer != nullptr) {
            spriteRenderer->SetFlip(speed.x < 0 ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
        }
    } else {
        if (animator != nullptr) {
            animator->SetAnimation("dead");
        }

        deathTimer.Update(dt);
        if (deathTimer.Get() > 5.0f) {
            associated.RequestDelete();
        }
    }
}

void Character::Render() {
}

void Character::Issue(Command task) {
    taskQueue.push(task);
}

Character::Command::Command(CommandType type, float x, float y) {
    this->type = type;
    pos = Vec2(x, y);
}
