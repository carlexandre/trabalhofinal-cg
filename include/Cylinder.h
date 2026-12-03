#pragma once
#include "Material.h"
#include "Object.h"
#include "Vector3.h"

class Cylinder : public Object
{
public:
    Cylinder(const Vector3& baseCenter, const Vector3& axis, float radius,
             float height, const Material& material);
    bool intersect(const Ray& ray, float tMin, float tMax, HitRecord& hit) const override;
    Vector3 topCenter() const;

private:
    Vector3 baseCenter_;
    Vector3 axis_;
    float radius_;
    float height_;
    Material material_;
};
