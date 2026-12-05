#pragma once
#include "renderizacao/Color.h"
#include "matematica/Vector3.h"

// Textura procedural em coordenadas do mundo (cm), no plano xz do chao.
class WoodTexture
{
public:
    static Color sample(const Vector3& point);
};
