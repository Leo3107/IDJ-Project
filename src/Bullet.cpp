#include "Bullet.h"
#include "GameObject.h"
#include "Animation.h"
#include "Animator.h"

Bullet::Bullet(GameObject& associated, float angle, int speed, float maxDistance)
    : Component(associated), speed(speed), damage(damage), maxDistance(maxDistance) {
    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, "Recursos/img/Bullet.png");
    associated.AddComponent(spriteRenderer);
}

void Bullet::Update(float dt) {
    float distance = speed * dt;
    associated.box.x += distance * cos(angle);
    associated.box.y += distance * sin(angle);
    traveledDistance += distance;

    if (traveledDistance >= maxDistance) {
        associated.RequestDelete();
    }
}

void Render();

int GetDamage(){
    return damage;
}