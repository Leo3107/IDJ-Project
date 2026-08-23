#include "Bullet.h"
#include "GameObject.h"
#include "SpriteRenderer.h"

static const float RAD_TO_DEG = 57.29577951308232f;

Bullet::Bullet(GameObject& associated, float angle, float speed, int damage, float maxDistance)
    : Component(associated), damage(damage) {
    this->speed = Vec2(1, 0).Rotated(angle) * speed;
    distanceLeft = maxDistance;

    associated.angleDeg = angle * RAD_TO_DEG;

    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, "recursos/img/Bullet.png");
    spriteRenderer->SetScale(0.5f, 0.5f);
    associated.AddComponent(spriteRenderer);

    Collider* collider = new Collider(associated, Vec2(0.5f, 0.5f), Vec2(0, 0));
    associated.AddComponent(collider);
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

int Bullet::GetDamage() {
    return damage;
}
