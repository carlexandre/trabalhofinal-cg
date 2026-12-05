#pragma once
#include "renderizacao/Material.h"
#include "geometria/Object.h"
#include "matematica/Vector3.h"

class Cone : public Object
{
public:
    Cone(const Vector3& baseCenter, const Vector3& axis, float radius,
         float height, const Material& material);
    bool intersect(const Ray& ray, float tMin, float tMax, HitRecord& hit) const override;

private:
    Vector3 baseCenter_;
    Vector3 axis_;
    float radius_;
    float height_;
    Material material_;
};
