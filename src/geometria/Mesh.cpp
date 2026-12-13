#include "geometria/Mesh.h"
#include <cmath>

Mesh::Mesh(std::vector<Vector3> vertices, std::vector<std::array<int, 3>> triangles,
           const Material& material)
    : vertices_(std::move(vertices)), triangles_(std::move(triangles)), material_(material) {}

Mesh Mesh::box(const Vector3& a, const Vector3& b, const Material& material)
{
    std::vector<Vector3> v = {
        {a.x, a.y, a.z}, {b.x, a.y, a.z}, {b.x, b.y, a.z}, {a.x, b.y, a.z},
        {a.x, a.y, b.z}, {b.x, a.y, b.z}, {b.x, b.y, b.z}, {a.x, b.y, b.z}};
    std::vector<std::array<int, 3>> t = {
        {0,1,2},{0,2,3}, {4,5,6},{4,6,7}, {0,3,7},{0,7,4},
        {1,2,6},{1,6,5}, {0,1,5},{0,5,4}, {3,2,6},{3,6,7}};
    return Mesh(std::move(v), std::move(t), material);
}

bool Mesh::intersect(const Ray& ray, float tMin, float tMax, HitRecord& hit) const
{
    bool found = false;
    float nearest = tMax;
    for (const auto& tri : triangles_)
    {
        const Vector3& a = vertices_[tri[0]];
        const Vector3 e1 = vertices_[tri[1]] - a;
        const Vector3 e2 = vertices_[tri[2]] - a;
        const Vector3 p = ray.direction.cross(e2);
        const float det = e1.dot(p);
        if (std::abs(det) < 1.0e-8f) continue;
        const float inv = 1.0f / det;
        const Vector3 s = ray.origin - a;
        const float u = s.dot(p) * inv;
        if (u < 0.0f || u > 1.0f) continue;
        const Vector3 q = s.cross(e1);
        const float v = ray.direction.dot(q) * inv;
        if (v < 0.0f || u + v > 1.0f) continue;
        const float t = e2.dot(q) * inv;
        if (t <= 0.0f || t < tMin || t > nearest) continue;

        nearest = t;
        hit.t = t;
        hit.point = ray.at(t);
        Vector3 n = e1.cross(e2).normalized();
        if (n.dot(ray.direction) > 0.0f) n = -n;   // normal sempre voltada para o raio
        hit.normal = n;
        hit.material = &material_;
        found = true;
    }
    return found;
}