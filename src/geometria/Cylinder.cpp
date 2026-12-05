#include "geometria/Cylinder.h"
#include <cmath>

Cylinder::Cylinder(const Vector3& baseCenter, const Vector3& axis, float radius,
                   float height, const Material& material)
    : baseCenter_(baseCenter), axis_(axis.normalized()),
      radius_(radius), height_(height), material_(material)
{
}

Vector3 Cylinder::topCenter() const
{
    return baseCenter_ + axis_ * height_;
}

bool Cylinder::intersect(const Ray& ray, float tMin, float tMax, HitRecord& hit) const
{
    const Vector3 q = ray.origin - baseCenter_;
    const float qAxis = q.dot(axis_);
    const float dAxis = ray.direction.dot(axis_);
    const Vector3 qRadial = q - axis_ * qAxis;
    const Vector3 dRadial = ray.direction - axis_ * dAxis;
    const float a = dRadial.dot(dRadial);
    const float b = 2.0f * qRadial.dot(dRadial);
    const float c = qRadial.dot(qRadial) - radius_ * radius_;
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

    // Superficie lateral do cilindro infinito, limitada a 0 <= u <= altura.
    if (a > 1.0e-10f)
    {
        const float discriminant = b * b - 4.0f * a * c;
        if (discriminant >= 0.0f)
        {
            const float root = std::sqrt(discriminant);
            const float roots[2] = {(-b - root) / (2.0f * a),
                                    (-b + root) / (2.0f * a)};
            for (float t : roots)
            {
                const float u = qAxis + t * dAxis;
                if (u >= 0.0f && u <= height_)
                {
                    const Vector3 radial = qRadial + dRadial * t;
                    accept(t, radial.normalized());
                }
            }
        }
    }

    // Duas tampas circulares.
    if (std::abs(dAxis) > 1.0e-7f)
    {
        const float capU[2] = {0.0f, height_};
        for (int index = 0; index < 2; ++index)
        {
            const float t = (capU[index] - qAxis) / dAxis;
            const Vector3 radial = qRadial + dRadial * t;
            if (radial.dot(radial) <= radius_ * radius_)
                accept(t, index == 0 ? -axis_ : axis_);
        }
    }
    return found;
}
