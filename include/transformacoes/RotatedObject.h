#pragma once

#include <cmath>
#include <stdexcept>
#include "geometria/Object.h"

class RotatedObject : public Object
{
public:
    RotatedObject(const Object& object, const Vector3& pivot, float angleDegrees,
                  const Vector3& axis = Vector3(0, 1, 0))
        : object_(object), pivot_(pivot)
    {
        setRotation(angleDegrees, axis);
    }

    void setRotation(float angleDegrees, const Vector3& axis)
    {
        const double length = std::hypot(double(axis.x), double(axis.y), double(axis.z));
        if (!std::isfinite(length) || length == 0.0 || !std::isfinite(angleDegrees))
            throw std::invalid_argument("a rotacao exige um eixo nao nulo e um angulo finito");

        identity_ = angleDegrees == 0.0f;
        // o quaternion unitario guarda o cosseno e o seno da metade do angulo.
        constexpr double degreesToHalfRadians = 3.14159265358979323846 / 360.0;
        const double halfAngle = angleDegrees * degreesToHalfRadians;
        const double axisFactor = std::sin(halfAngle) / length;
        scalar_ = static_cast<float>(std::cos(halfAngle));
        imaginary_ = Vector3(static_cast<float>(axis.x * axisFactor),
                             static_cast<float>(axis.y * axisFactor),
                             static_cast<float>(axis.z * axisFactor));
    }

    bool intersect(const Ray& ray, float tMin, float tMax,
                   HitRecord& hit) const override
    {
        if (identity_)
            return object_.intersect(ray, tMin, tMax, hit);

        // o conjugado desfaz a rotacao para testar o raio na forma original.
        const Ray originalRay(
            pivot_ + rotate(ray.origin - pivot_, -imaginary_),
            rotate(ray.direction, -imaginary_));

        if (!object_.intersect(originalRay, tMin, tMax, hit))
            return false;

        hit.point = ray.at(hit.t);
        // a normal volta para o mundo para acompanhar a iluminacao.
        hit.normal = rotate(hit.normal, imaginary_);
        return true;
    }

private:
    static Vector3 cross(const Vector3& a, const Vector3& b)
    {
        return Vector3(a.y * b.z - a.z * b.y,
                       a.z * b.x - a.x * b.z,
                       a.x * b.y - a.y * b.x);
    }

    Vector3 rotate(const Vector3& vector, const Vector3& imaginary) const
    {
        const Vector3 twiceCross = 2.0f * cross(imaginary, vector);
        return vector + scalar_ * twiceCross + cross(imaginary, twiceCross);
    }

    const Object& object_;
    Vector3 pivot_;
    bool identity_;
    float scalar_;
    Vector3 imaginary_;
};
