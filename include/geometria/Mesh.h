#pragma once
#include <array>
#include <vector>
#include "renderizacao/Material.h"
#include "geometria/Object.h"

class Mesh : public Object
{
public:
    Mesh(std::vector<Vector3> vertices, std::vector<std::array<int, 3>> triangles,
         const Material& material);
    // 8 vertices e 12 triangulos
    static Mesh box(const Vector3& minCorner, const Vector3& maxCorner, const Material& material);
    bool intersect(const Ray& ray, float tMin, float tMax, HitRecord& hit) const override;

private:
    std::vector<Vector3> vertices_;
    std::vector<std::array<int, 3>> triangles_;
    Material material_;
};