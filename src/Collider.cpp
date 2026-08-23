#include "Collider.h"


Collider::Collider(GameObject& associated, Vec2 scale, Vec2 offset) {
    scale = scale;
    offset = offset;
}

Collider::Update(float dt) {
    (void)dt;
    box = associated.box;
    box.w *= scale.x;
    box.h *= scale.y;
    box.x += (offset.x * scale.x);
    box.y += (offset.y * scale.y);
}

Collider::Render() {

}

Collider::SetScale(Vec2 scale) {
    this->scale = scale;
}

Collider::SetOffset(Vec2 offset) {
    this->offset = offset;
}   
