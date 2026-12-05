#pragma once

#include "renderizacao/Color.h"
#include "renderizacao/WoodTexture.h"

class Material
{
public:
    Material(const Color& difusa, const Color& especular, const Color& ambiente, float expoenteEspecular, bool madeira = false)
        : Kd(difusa), Ke(especular), Ka(ambiente), m(expoenteEspecular), woodTexture(madeira)
    {
    }

    // Os tres coeficientes recebem a mesma amostra da textura no ponto PI.
    Material at(const Vector3& point) const
    {
        if (!woodTexture)
            return *this;
        const Color wood = WoodTexture::sample(point);
        return Material(wood, wood, wood, m);
    }

    Color Kd;
    Color Ke;
    Color Ka;
    float m;
    bool woodTexture;
};
