#include "cena/Scene.h"

void Scene::add(const Object& object)
{
    objects_.push_back(&object);
}

bool Scene::closestHit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const
{
    bool found = false;
    float nearest = tMax;
    for (const Object* object : objects_)
    {
        HitRecord candidate;
        if (object->intersect(ray, tMin, nearest, candidate))
        {
            nearest = candidate.t;
            // Bianca e Caio — associem ao acerto a identidade da peça para que o clique possa identificá-la.
            hit = candidate;
            found = true;
        }
    }
    return found;
}

bool Scene::occluded(const Ray& ray, float tMin, float tMax) const
{
    HitRecord ignored;
    for (const Object* object : objects_)
    {
        if (object->intersect(ray, tMin, tMax, ignored))
            return true;
    }
    return false;
}
