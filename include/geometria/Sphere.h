#pragma once

#include "geometria/HitRecord.h"
#include "renderizacao/Material.h"
#include "matematica/Ray.h"
#include "matematica/Vector3.h"
#include "geometria/Object.h"

class Sphere : public Object
{
public:
    Sphere(const Vector3& centro, float raio, const Material& material);
    void setGeometry(const Vector3& center, float radius);

    bool intersect(const Ray& raio, float tMin, float tMax, HitRecord& hit) const override;
    bool occludes(const Ray& raio, float tMin, float tMax) const;

private:
    Vector3 center_;
    float radius_;
    Material material_;
};
