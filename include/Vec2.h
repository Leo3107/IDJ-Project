#pragma once

class Vec2 {
public:
    float x, y;

    Vec2();
    Vec2(float x, float y);

    Vec2 operator+(Vec2 other) const;
    Vec2 operator-(Vec2 other) const;
    Vec2 operator*(float scalar) const;

    Vec2& operator+=(Vec2 other);
    Vec2& operator-=(Vec2 other);

    float Magnitude() const;
    Vec2 Normalized() const;
    float Distance(Vec2 other) const;

    // Inclinacao do vetor em relacao ao eixo x (radianos). Para a inclinacao
    // da reta entre dois pontos p1 e p2, use (p2 - p1).Angle().
    float Angle() const;

    // Rotaciona o vetor em torno da origem por um angulo (radianos).
    Vec2 Rotated(float angle) const;
};
