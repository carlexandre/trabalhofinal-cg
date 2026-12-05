#pragma once
#include "geometria/Object.h"

// Cubo unitario [-0.5, 0.5]^3, com escala uniforme e translacao.
class Cube : public Object
{
public:
    Cube(const Vector3& baseCenter, float edge, const Material& material, float angleYDegrees = 0.0f);
    bool intersect(const Ray& ray, float tMin, float tMax, HitRecord& hit) const override;
    Vector3 toWorld(const Vector3& localPoint) const;
    Vector3 center() const { return translation_; }
    float edge() const { return scale_; }

private:
    Vector3 translation_;
    float scale_;
    Material material_;
    float angleYRadians_;
};


