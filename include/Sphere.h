#pragma once

#include "HitRecord.h"
#include "Material.h"
#include "Ray.h"
#include "Vector3.h"
#include "Object.h"

class Sphere : public Object
{
public:
    Sphere(const Vector3& centro, float raio, const Material& material);

    bool intersect(const Ray& raio, float tMin, float tMax, HitRecord& hit) const override;
    bool occludes(const Ray& raio, float tMin, float tMax) const;

private:
    Vector3 center_;
    float radius_;
    Material material_;
};
