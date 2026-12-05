#include "geometria/Cone.h"
#include <cmath>

Cone::Cone(const Vector3& baseCenter, const Vector3& axis, float radius,
           float height, const Material& material)
    : baseCenter_(baseCenter), axis_(axis.normalized()),
      radius_(radius), height_(height), material_(material)
{
}

bool Cone::intersect(const Ray& ray, float tMin, float tMax, HitRecord& hit) const
{
    const Vector3 q = ray.origin - baseCenter_;
    const float qAxis = q.dot(axis_);
    const float dAxis = ray.direction.dot(axis_);
    const Vector3 qRadial = q - axis_ * qAxis;
    const Vector3 dRadial = ray.direction - axis_ * dAxis;
    const float k2 = (radius_ / height_) * (radius_ / height_);
    const float remaining = height_ - qAxis;
    const float a = dRadial.dot(dRadial) - k2 * dAxis * dAxis;
    const float b = 2.0f * (qRadial.dot(dRadial) + k2 * remaining * dAxis);
    const float c = qRadial.dot(qRadial) - k2 * remaining * remaining;
    float bestT = tMax;
    bool found = false;

    auto accept = [&](float t, const Vector3& normal)
    {
        if (t > 0.0f && t >= tMin && t <= bestT)
        {
            bestT = t;
            hit.t = t;
            hit.point = ray.at(t);
            hit.normal = normal;
            hit.material = &material_;
            found = true;
        }
    };
    auto checkSide = [&](float t)
    {
        const float u = qAxis + t * dAxis;
        if (u >= 0.0f && u <= height_)
        {
            const Vector3 radial = qRadial + dRadial * t;
            // Gradiente da superficie implicita: normal externa.
            const Vector3 gradient = radial + axis_ * (k2 * (height_ - u));
            accept(t, gradient.length() > 1.0e-7f ? gradient.normalized() : axis_);
        }
    };

    if (std::abs(a) < 1.0e-10f)
    {
        if (std::abs(b) > 1.0e-10f)
            checkSide(-c / b);
    }
    else
    {
        const float discriminant = b * b - 4.0f * a * c;
        if (discriminant >= 0.0f)
        {
            const float root = std::sqrt(discriminant);
            checkSide((-b - root) / (2.0f * a));
            checkSide((-b + root) / (2.0f * a));
        }
    }

    // Tampa circular na base; a ponta superior nao tem area.
    if (std::abs(dAxis) > 1.0e-7f)
    {
        const float t = -qAxis / dAxis;
        const Vector3 radial = qRadial + dRadial * t;
        if (radial.dot(radial) <= radius_ * radius_)
            accept(t, -axis_);
    }
    return found;
}
