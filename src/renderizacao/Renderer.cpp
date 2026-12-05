#include "renderizacao/Renderer.h"
#include <algorithm>
#include <cmath>
#include <limits>

Color Renderer::shade(const Ray& viewRay, const HitRecord& hit, const Scene& scene,
                      const PointLight& light, const Color& ambientLight) const
{
    const Material material = hit.material->at(hit.point);
    // Carlos — esta parcela permanece visível na sombra. Ajuste as intensidades e os materiais na cena.
    const Color ambient = ambientLight * material.Ka;
    const Vector3 toLight = light.position - hit.point;
    const float distanceToLight = toLight.length();
    constexpr float epsilon = 1.0e-3f;
    if (distanceToLight <= epsilon)
        return ambient.clamped();

    const Vector3 l = toLight / distanceToLight;
    const Vector3 n = hit.normal.normalized();
    const float diffuseFactor = std::max(0.0f, n.dot(l));
    if (diffuseFactor <= 0.0f)
        return ambient.clamped();

    // Todos os objetos podem bloquear a luz antes de ela chegar a PI.
    const Ray shadowRay(hit.point + l * epsilon, l);
    if (scene.occluded(shadowRay, 0.0f, distanceToLight - epsilon))
        return ambient.clamped();

    const Vector3 v = (-viewRay.direction).normalized();
    const Vector3 r = (2.0f * n.dot(l) * n - l).normalized();
    const float specularFactor = std::pow(std::max(0.0f, v.dot(r)), material.m);
    const Color diffuse = (light.intensity * material.Kd) * diffuseFactor;
    const Color specular = (light.intensity * material.Ke) * specularFactor;
    return (ambient + diffuse + specular).clamped();
}

void Renderer::render(Framebuffer& framebuffer, const Scene& scene,
                      const PointLight& light, const Color& ambientLight,
                      const Color& missColor) const
{
    // Janela ampliada para enquadrar a base inteira do cubo nesta nova cena.
    // Bianca — a janela e o olho estão fixos. A câmera e o pick deverão usar a mesma geração de raios.
    constexpr float wJanela = 70.0f;
    constexpr float hJanela = 70.0f;
    constexpr float dJanela = 30.0f;
    const int nCol = framebuffer.width();
    const int nLin = framebuffer.height();
    const float Dx = wJanela / static_cast<float>(nCol);
    const float Dy = hJanela / static_cast<float>(nLin);
    const Vector3 eye(0.0f, 0.0f, 0.0f);

    for (int l = 0; l < nLin; ++l)
    {
        const float y = hJanela / 2.0f - Dy / 2.0f - l * Dy;
        for (int c = 0; c < nCol; ++c)
        {
            const float x = -wJanela / 2.0f + Dx / 2.0f + c * Dx;
            const Ray viewRay(eye, Vector3(x, y, -dJanela));
            HitRecord hit;
            const bool found = scene.closestHit(
                viewRay, 0.0f, std::numeric_limits<float>::infinity(), hit);
            framebuffer.setPixel(c, l, found
                ? shade(viewRay, hit, scene, light, ambientLight)
                : missColor);
        }
    }
}
