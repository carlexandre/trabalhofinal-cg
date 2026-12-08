#include "cena/Scene.h"

int Scene::add(const Object& object, const std::string& name)
{
    objects_.push_back(&object);
    const int id = static_cast<int>(objects_.size()) - 1;
    names_.push_back(name.empty() ? "objeto " + std::to_string(id) : name);
    return id;
}

const std::string& Scene::nameOf(int objectId) const
{
    static const std::string background = "fundo";
    if (objectId < 0 || objectId >= static_cast<int>(names_.size()))
        return background;
    return names_[static_cast<std::size_t>(objectId)];
}

bool Scene::closestHit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const
{
    bool found = false;
    float nearest = tMax;
    for (std::size_t i = 0; i < objects_.size(); ++i)
    {
        HitRecord candidate;
        if (objects_[i]->intersect(ray, tMin, nearest, candidate))
        {
            nearest = candidate.t;
            hit = candidate;
            hit.objectId = static_cast<int>(i);  // identidade da peca, usada pelo pick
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
