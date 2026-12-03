#pragma once
#include "Framebuffer.h"
#include "PointLight.h"
#include "Scene.h"

class Renderer
{
public:
    Color shade(const Ray& viewRay, const HitRecord& hit, const Scene& scene,
                const PointLight& light, const Color& ambientLight) const;
    void render(Framebuffer& framebuffer, const Scene& scene,
                const PointLight& light, const Color& ambientLight,
                const Color& missColor) const;
};
