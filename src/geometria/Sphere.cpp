#include "geometria/Sphere.h"

#include <cmath>

Sphere::Sphere(const Vector3& centro, float raio, const Material& material)
    : center_(centro), radius_(raio), material_(material)
{
}

bool Sphere::intersect(const Ray& raio, float tMin, float tMax, HitRecord& hit) const
{
    const Vector3 olhoAteCentro = raio.origin - center_;
    const float a = raio.direction.dot(raio.direction);
    const float b = 2.0f * olhoAteCentro.dot(raio.direction);
    const float c = olhoAteCentro.dot(olhoAteCentro) - radius_ * radius_;
    const float discriminante = b * b - 4.0f * a * c;

    if (discriminante < 0.0f)
    {
        return false;
    }

    const float raiz = std::sqrt(discriminante);
    float t = (-b - raiz) / (2.0f * a);

    if (t <= 0.0f || t < tMin || t > tMax)
    {
        t = (-b + raiz) / (2.0f * a);
        if (t <= 0.0f || t < tMin || t > tMax)
        {
            return false;
        }
    }

    hit.t = t;
    hit.point = raio.at(t);
    hit.normal = (hit.point - center_) / radius_;
    hit.material = &material_;
    return true;
}

bool Sphere::occludes(const Ray& raio, float tMin, float tMax) const
{
    HitRecord hit;
    return intersect(raio, tMin, tMax, hit);
}
