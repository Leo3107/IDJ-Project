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
    box.x += offset.x;
    box.y += offset.y;
}

Collider::Render() {

}
