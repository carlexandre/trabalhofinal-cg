#pragma once

#include "matematica/Vector3.h"

class Ray
{
public:
    Vector3 origin;
    Vector3 direction;

    Ray(const Vector3& origem, const Vector3& direcao);
    Vector3 at(float t) const;
};
