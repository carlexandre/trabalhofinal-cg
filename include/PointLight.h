#pragma once

#include "Color.h"
#include "Vector3.h"

class PointLight
{
public:
    PointLight(const Vector3& posicao, const Color& intensidade)
        : position(posicao), intensity(intensidade)
    {
    }

    Vector3 position;
    Color intensity;
};
