#include "geometria/Cube.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace
{
Vector3 rotateAroundY(const Vector3& vector, float radians)
{
    const float cosine = std::cos(radians);
    const float sine = std::sin(radians);

    return Vector3(
        cosine * vector.x + sine * vector.z,
        vector.y,
        -sine * vector.x + cosine * vector.z);
}
}

Cube::Cube(const Vector3& baseCenter, float edge, const Material& material,
           float angleYDegrees)
    : translation_(baseCenter + Vector3(0.0f, edge / 2.0f, 0.0f)),
      scale_(edge), material_(material),
    angleYRadians_(angleYDegrees * (3.14159265f / 180.0f))
    
{
    if (!std::isfinite(edge) || edge <= 0.0f)
    throw std::invalid_argument("A aresta do cubo deve ser positiva e finita.");
}

Vector3 Cube::toWorld(const Vector3& localPoint) const
{
    // M = T * S: primeiro escala, depois translada.
    // Carlos — esta escala é uniforme. Para girar a raquete, definam um pivô comum à cabeça e ao cabo.
    return translation_ + rotateAroundY(localPoint * scale_, angleYRadians_);
}

bool Cube::intersect(const Ray& ray, float tMin, float tMax, HitRecord& hit) const
{
    const Vector3 localOrigin =
        rotateAroundY(ray.origin - translation_, -angleYRadians_) / scale_;
    const Vector3 localDirection =
        rotateAroundY(ray.direction, -angleYRadians_) / scale_;
    const float origin[3] = {localOrigin.x, localOrigin.y, localOrigin.z};
    const float direction[3] = {localDirection.x, localDirection.y, localDirection.z};
    const Vector3 axes[3] = {Vector3(1, 0, 0), Vector3(0, 1, 0), Vector3(0, 0, 1)};

    float enter = -std::numeric_limits<float>::infinity();
    float leave = std::numeric_limits<float>::infinity();
    Vector3 enterNormal, leaveNormal;
    for (int axis = 0; axis < 3; ++axis)
    {
        if (std::abs(direction[axis]) < 1.0e-12f)
        {
            if (origin[axis] < -0.5f || origin[axis] > 0.5f)
                return false;
            continue;
        }
        float first = (-0.5f - origin[axis]) / direction[axis];
        float last = (0.5f - origin[axis]) / direction[axis];
        Vector3 firstNormal = -axes[axis];
        Vector3 lastNormal = axes[axis];
        if (first > last)
        {
            std::swap(first, last);
            std::swap(firstNormal, lastNormal);
        }
        if (first > enter) { enter = first; enterNormal = firstNormal; }
        if (last < leave) { leave = last; leaveNormal = lastNormal; }
        if (enter > leave)
            return false;
    }

    float t = enter;
    Vector3 normal = enterNormal;
    if (t <= 0.0f || t < tMin)
    {
        t = leave;
        normal = leaveNormal;
    }
    if (!std::isfinite(t) || t <= 0.0f || t < tMin || t > tMax)
        return false;

    hit.t = t;
    hit.point = ray.at(t);
    // Escala uniforme positiva: a normal unitária nao muda de direcao.
    hit.normal = rotateAroundY(normal, angleYRadians_);
    hit.material = &material_;
    return true;
}
