#include <cmath>
#include <cstdlib>
#include <iostream>
#include "cena/AssignmentScene.h"
#include "renderizacao/Renderer.h"
#include "renderizacao/WoodTexture.h"

namespace
{
void require(bool condition, const char* message)
{
    if (!condition)
    {
        std::cerr << "FALHOU: " << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}
bool near(float a, float b) { return std::abs(a - b) < 1.0e-3f; }
bool sameColor(const Color& a, const Color& b)
{
    return near(a.r, b.r) && near(a.g, b.g) && near(a.b, b.b);
}
}

int main()
{
    const Color pink(1.0f, 0.078f, 0.576f);
    const Material material(pink, pink, pink, 10.0f);
    const Cube cube(Vector3(0, -150, -165), 40.0f, material);
    const Vector3 base = cube.toWorld(Vector3(0, -0.5f, 0));
    const Vector3 corner = cube.toWorld(Vector3(0.5f, 0.5f, 0.5f));
    require(near(base.y, -150) && near(base.z, -165), "translacao conserva centro da base");
    require(near(corner.x, 20) && near(corner.y, -110) && near(corner.z, -145),
            "escala e translacao do cubo unitario");

    HitRecord hit;
    const Ray frontRay(Vector3(0, -130, 0), Vector3(0, 0, -1));
    require(cube.intersect(frontRay, 0, 1000, hit) && near(hit.t, 145),
            "t preservado pela transformacao inversa do raio");
    require(near(hit.normal.z, 1), "normal externa da face frontal");
    require(!cube.intersect(frontRay, 0, 144, hit), "limite de distancia da fonte");
    require(cube.intersect(Ray(cube.center(), Vector3(1, 0, 0)), 0, 1000, hit)
            && near(hit.t, 20) && near(hit.normal.x, 1), "raio interno encontra saida");
    require(!cube.intersect(Ray(Vector3(21, -130, 0), Vector3(0, 0, -1)), 0, 1000, hit),
            "raio paralelo fora das faces nao acerta");
    require(!cube.intersect(Ray(Vector3(0, -130, 0), Vector3(0, 0, 1)), 0, 1000, hit),
            "intersecao atras do olho descartada");

    Material wood(Color(), Color(), Color(), 10.0f, true);
    const Vector3 p1(-13, -150, -117), p2(-8, -150, -113);
    const Material sample = wood.at(p1);
    require(sameColor(sample.Ka, sample.Kd) && sameColor(sample.Kd, sample.Ke),
            "madeira aplicada a Ka, Kd e Ke");
    require(!sameColor(sample.Kd, wood.at(p2).Kd), "textura varia espacialmente");
    require(sameColor(sample.Kd, wood.at(Vector3(p1.x, 50, p1.z)).Kd),
            "mapeamento da madeira usa x e z");

    AssignmentScene assignment;
    auto aim = [&](const Vector3& point)
    {
        HitRecord result;
        require(assignment.scene.closestHit(Ray(Vector3(), point), 0, 10000, result),
                "raio deve atingir algum objeto");
        return result;
    };
    require(sameColor(aim(Vector3(-80, -135, -160)).material->Kd, pink), "cubo visivel");
    require(sameColor(aim(Vector3(0, -112, -200)).material->Kd, Color(0.824f, 0.706f, 0.549f)),
            "tronco do cilindro visivel");
    require(sameColor(aim(Vector3(30, 0, -200)).material->Kd, Color(0, 1, 0.498f)),
            "cone visivel");
    require(sameColor(aim(Vector3(11.34f, 93.66f, -192.93f)).material->Kd, Color(0.85f, 0.85f, 0.85f)),
            "esfera branca visivel sobre cone");
    const HitRecord floor = aim(Vector3(110, -150, -150));
    require(floor.material->woodTexture && near(floor.point.y, -150), "chao com textura");
    require(near(aim(Vector3(200, 0, -100)).point.x, 200), "parede direita");
    require(near(aim(Vector3(-200, 0, -100)).point.x, -200), "parede esquerda");
    require(near(aim(Vector3(150, 0, -400)).point.z, -400), "parede frontal");
    require(near(aim(Vector3(0, 150, -100)).point.y, 150), "teto");

    HitRecord shadow;
    shadow.point = Vector3(0, -150, -300);
    shadow.normal = Vector3(0, 1, 0);
    shadow.material = &wood;
    Renderer renderer;
    const Color shadowColor = renderer.shade(Ray(Vector3(), shadow.point), shadow,
        assignment.scene, assignment.light, assignment.ambientLight);
    require(sameColor(shadowColor, wood.at(shadow.point).Ka * assignment.ambientLight),
            "sombra conserva textura na parcela ambiente");

    Framebuffer preview(80, 80);
    renderer.render(preview, assignment.scene, assignment.light,
                    assignment.ambientLight, Color(1, 0, 1));
    int green = 0, pinkPixels = 0;
    for (int i = 0; i < 80 * 80; ++i)
    {
        const auto* rgb = preview.data() + 3 * i;
        if (rgb[1] > 2 * rgb[0] && rgb[1] > rgb[2]) ++green;
        if (rgb[0] > 2 * rgb[1] && rgb[2] > 2 * rgb[1] && rgb[0] > rgb[2]) ++pinkPixels;
    }
    require(green > 100 && pinkPixels > 10, "imagem renderizada contem cone e cubo");
    std::cout << "Todos os testes da Tarefa 5 passaram.\n";
}
