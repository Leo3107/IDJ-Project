#pragma once

class Collider {
public:
    Collider(GameObject& associated, Vec2 scale = Vec2(1, 1), Vec2 offset = Vec2(0, 0));

    Rect box;

    void Update(float dt) override;
    void Render() override;
    SetScale(Vec2 scale);
    SetOffset(Vec2 offset);

private:
    Vec2 scale;
    Vec2 offset;
};

   