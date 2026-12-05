#include "geometria/Plane.h"

#include <cmath>

Plane::Plane(const Vector3& point, const Vector3& normal, const Material& material)
    : point_(point), normal_(normal.normalized()), material_(material)
{
}

bool Plane::intersect(const Ray& ray, float tMin, float tMax, HitRecord& hit) const
{
    const float denominator = normal_.dot(ray.direction);
    if (std::abs(denominator) < 1.0e-7f)
    {
        return false;
    }

    const float t = (point_ - ray.origin).dot(normal_) / denominator;
    if (t <= 0.0f || t < tMin || t > tMax)
    {
        return false;
    }

    hit.t = t;
    hit.point = ray.at(t);
    hit.normal = normal_;
    hit.material = &material_;
    return true;
}
