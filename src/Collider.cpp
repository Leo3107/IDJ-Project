#include "Collider.h"
#include "GameObject.h"

#ifdef DEBUG
#include "Camera.h"
#include "Game.h"
#endif

static const float DEG_TO_RAD = 0.017453292519943295f;

Collider::Collider(GameObject& associated, Vec2 scale, Vec2 offset)
    : Component(associated), scale(scale), offset(offset) {
}

void Collider::Update(float dt) {
    (void)dt;

    box = associated.box;
    box.w *= scale.x;
    box.h *= scale.y;

    Vec2 center = associated.box.Center() + offset.Rotated((float)associated.angleDeg * DEG_TO_RAD);
    box.x = center.x - box.w / 2;
    box.y = center.y - box.h / 2;
}

void Collider::Render() {
#ifdef DEBUG
    SDL_Renderer* renderer = Game::GetInstance().GetRenderer();
    Vec2 camPos = Game::GetInstance().GetCamera().pos;
    Vec2 center = box.Center();
    float angle = (float)associated.angleDeg * DEG_TO_RAD;

    Vec2 corners[] = { Vec2(box.x, box.y),
                       Vec2(box.x + box.w, box.y),
                       Vec2(box.x + box.w, box.y + box.h),
                       Vec2(box.x, box.y + box.h) };

    SDL_FPoint points[5];
    for (int i = 0; i < 4; i++) {
        Vec2 point = (corners[i] - center).Rotated(angle) + center - camPos;
        points[i] = { point.x, point.y };
    }
    points[4] = points[0];

    // Restaura a cor de desenho, senao o SDL_RenderClear passa a usar vermelho.
    Uint8 r, g, b, a;
    SDL_GetRenderDrawColor(renderer, &r, &g, &b, &a);
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, SDL_ALPHA_OPAQUE);
    SDL_RenderLines(renderer, points, 5);
    SDL_SetRenderDrawColor(renderer, r, g, b, a);
#endif
}

void Collider::SetScale(Vec2 scale) {
    this->scale = scale;
}

void Collider::SetOffset(Vec2 offset) {
    this->offset = offset;
}
