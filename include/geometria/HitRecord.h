#pragma once

#include "renderizacao/Material.h"
#include "matematica/Vector3.h"

class HitRecord
{
public:
    float t = 0.0f;
    Vector3 point;
    Vector3 normal;
    const Material* material = nullptr;
        int objectId = -1;  // preenchido por Scene::closestHit (indice da peca)
};
