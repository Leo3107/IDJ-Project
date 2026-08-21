#include "SpriteRenderer.h"
#include "GameObject.h"

SpriteRenderer::SpriteRenderer(GameObject& associated) : Component(associated), sprite() {
}

SpriteRenderer::SpriteRenderer(GameObject& associated, std::string file, int frameCountW, int frameCountH)
    : Component(associated), sprite(file, frameCountW, frameCountH) {
    // this-> desambigua do parametro "associated", que sombreia o membro herdado.
    this->associated.box.w = (float)sprite.GetWidth();
    this->associated.box.h = (float)sprite.GetHeight();
    SetFrame(0);
}

void SpriteRenderer::Open(std::string file) {
    sprite.Open(file);
    associated.box.w = (float)sprite.GetWidth();
    associated.box.h = (float)sprite.GetHeight();
}

void SpriteRenderer::SetFrameCount(int frameCountW, int frameCountH) {
    sprite.SetFrameCount(frameCountW, frameCountH);
}

void SpriteRenderer::SetFrame(int frame, SDL_FlipMode flip) {
    sprite.SetFrame(frame);
    sprite.SetFlip(flip);
}

void SpriteRenderer::SetFlip(SDL_FlipMode flip) {
    sprite.SetFlip(flip);
}

void SpriteRenderer::SetCameraFollower(bool value) {
    sprite.cameraFollower = value;
}

void SpriteRenderer::SetScale(float scaleX, float scaleY) {
    Vec2 center = associated.box.Center();

    sprite.SetScale(scaleX, scaleY);

    associated.box.w = (float)sprite.GetWidth();
    associated.box.h = (float)sprite.GetHeight();
    associated.box.x = center.x - associated.box.w / 2;
    associated.box.y = center.y - associated.box.h / 2;
}

void SpriteRenderer::Update(float dt) {
    (void)dt;
}

void SpriteRenderer::Render() {
    sprite.Render((int)associated.box.x, (int)associated.box.y, (int)associated.box.w, (int)associated.box.h, (float)associated.angleDeg);
}
