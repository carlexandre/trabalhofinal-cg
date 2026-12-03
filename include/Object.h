#pragma once
#include "HitRecord.h"
#include "Ray.h"

class Object
{
public:
    virtual ~Object() = default;
    virtual bool intersect(const Ray& ray, float tMin, float tMax, HitRecord& hit) const = 0;
};
