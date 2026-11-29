#include "Bullet.h"
#include "GameObject.h"
#include "SpriteRenderer.h"
#include "Collider.h"
#include "Character.h"
#include "Zombie.h"

static const float RAD_TO_DEG = 57.29577951308232f;
// Bullet.png aponta para cima, enquanto o angulo zero do jogo aponta para a direita.
static const float SPRITE_ANGLE_OFFSET = 90.0f;

Bullet::Bullet(GameObject& associated, float angle, float speed, int damage, float maxDistance, bool targetsPlayer)
    : Component(associated), targetsPlayer(targetsPlayer), damage(damage) {
    this->speed = Vec2(1, 0).Rotated(angle) * speed;
    distanceLeft = maxDistance;

    associated.angleDeg = angle * RAD_TO_DEG + SPRITE_ANGLE_OFFSET;

    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, "recursos/img/Bullet.png");
    spriteRenderer->SetScale(0.5f, 0.5f);
    associated.AddComponent(spriteRenderer);
}

void Bullet::Start() {
    associated.AddComponent(new Collider(associated));
}

void Bullet::Update(float dt) {
    Vec2 displacement = speed * dt;
    associated.box.x += displacement.x;
    associated.box.y += displacement.y;

    distanceLeft -= displacement.Magnitude();

    if (distanceLeft <= 0) {
        associated.RequestDelete();
    }
}

void Bullet::Render() {
}

void Bullet::NotifyCollision(GameObject& other) {
    Character* character = other.GetComponent<Character>();
    bool hitCharacter = character != nullptr && targetsPlayer == (character == Character::player);

    if (hitCharacter || other.GetComponent<Zombie>() != nullptr) {
        associated.RequestDelete();
    }
}

int Bullet::GetDamage() {
    return damage;
}
