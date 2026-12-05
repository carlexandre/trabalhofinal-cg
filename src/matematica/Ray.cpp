#include "matematica/Ray.h"

Ray::Ray(const Vector3& origem, const Vector3& direcao)
    : origin(origem), direction(direcao.normalized())
{
}

Vector3 Ray::at(float t) const
{
    return origin + direction * t;
}
