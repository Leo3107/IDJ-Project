#pragma once

#include "Vec2.h"

class Rect {
public:
    float x, y, w, h;

    Rect();
    Rect(float x, float y, float w, float h);

    Rect operator+(Vec2 vec) const;
    Rect operator-(Vec2 vec) const;
    Rect& operator+=(Vec2 vec);
    Rect& operator-=(Vec2 vec);

    Vec2 Center() const;
    float Distance(Rect other) const;
    bool Contains(Vec2 point) const;
};
