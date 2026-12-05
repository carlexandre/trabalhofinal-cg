#pragma once

#include "geometria/HitRecord.h"
#include "matematica/Ray.h"
#include "geometria/Object.h"

class Plane : public Object
{
public:
    Plane(const Vector3& point, const Vector3& normal, const Material& material);
    bool intersect(const Ray& ray, float tMin, float tMax, HitRecord& hit) const override;

private:
    Vector3 point_;
    Vector3 normal_;
    Material material_;
};
