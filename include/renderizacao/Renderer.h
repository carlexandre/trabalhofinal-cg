#pragma once
#include "camera/Camera.h"
#include "renderizacao/Framebuffer.h"
#include "renderizacao/PointLight.h"
#include "cena/Scene.h"

class Renderer
{
public:
    Color shade(const Ray& viewRay, const HitRecord& hit, const Scene& scene,
                const PointLight& light, const Color& ambientLight) const;
    void render(Framebuffer& framebuffer, const Scene& scene, const Camera& camera,
                const PointLight& light, const Color& ambientLight,
                const Color& missColor) const;
    // Pick: usa a MESMA geracao de raios do render. false = clique no fundo.
    bool pick(const Scene& scene, const Camera& camera, int col, int row,
              int nCol, int nRow, HitRecord& hit) const;
};