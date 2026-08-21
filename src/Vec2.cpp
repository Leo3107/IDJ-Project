#include "Vec2.h"

#include <cmath>

Vec2::Vec2() {
    x = 0;
    y = 0;
}

Vec2::Vec2(float x, float y) {
    this->x = x;
    this->y = y;
}

Vec2 Vec2::operator+(Vec2 other) const {
    return Vec2(x + other.x, y + other.y);
}

Vec2 Vec2::operator-(Vec2 other) const {
    return Vec2(x - other.x, y - other.y);
}

Vec2 Vec2::operator*(float scalar) const {
    return Vec2(x * scalar, y * scalar);
}

Vec2& Vec2::operator+=(Vec2 other) {
    x += other.x;
    y += other.y;
    return *this;
}

Vec2& Vec2::operator-=(Vec2 other) {
    x -= other.x;
    y -= other.y;
    return *this;
}

float Vec2::Magnitude() const {
    return std::sqrt(x * x + y * y);
}

Vec2 Vec2::Normalized() const {
    float mag = Magnitude();
    if (mag == 0) {
        return Vec2(0, 0);
    }
    return Vec2(x / mag, y / mag);
}

float Vec2::Distance(Vec2 other) const {
    return (*this - other).Magnitude();
}

float Vec2::Angle() const {
    return std::atan2(y, x);
}

Vec2 Vec2::Rotated(float angle) const {
    float cosA = std::cos(angle);
    float sinA = std::sin(angle);
    return Vec2(x * cosA - y * sinA, y * cosA + x * sinA);
}

