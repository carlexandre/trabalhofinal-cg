#pragma once

#include "Material.h"
#include "Vector3.h"

class HitRecord
{
public:
    float t = 0.0f;
    Vector3 point;
    Vector3 normal;
    const Material* material = nullptr;
};
