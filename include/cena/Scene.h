#pragma once
#include <vector>
#include "geometria/Object.h"

class Scene
{
public:
    void add(const Object& object);
    bool closestHit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const;
    bool occluded(const Ray& ray, float tMin, float tMax) const;

private:
    // Os objetos sao criados no main e permanecem vivos durante a renderizacao.
    std::vector<const Object*> objects_;
};
