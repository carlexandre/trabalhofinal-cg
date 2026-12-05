#pragma once
#include "geometria/HitRecord.h"
#include "matematica/Ray.h"

class Object
{
public:
    virtual ~Object() = default;
    virtual bool intersect(const Ray& ray, float tMin, float tMax, HitRecord& hit) const = 0;
};
