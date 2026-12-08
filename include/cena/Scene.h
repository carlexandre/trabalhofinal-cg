#pragma once
#include <string>
#include <vector>
#include "geometria/Object.h"

class Scene
{
public:
    // Devolve o id da peca. Sem nome, a peca recebe "objeto N".
    int add(const Object& object, const std::string& name = "");
    bool closestHit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const;
    bool occluded(const Ray& ray, float tMin, float tMax) const;
    // Nome da peca atingida (hit.objectId); "fundo" se id invalido.
    const std::string& nameOf(int objectId) const;

private:
    // Os objetos sao criados no main e permanecem vivos durante a renderizacao.
    std::vector<const Object*> objects_;
    std::vector<std::string> names_;
};