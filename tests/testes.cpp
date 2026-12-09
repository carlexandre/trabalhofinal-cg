#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>
#include "camera/Camera.h"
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
    // Camera equivalente ao olho/janela fixos de antes: Eye na origem, visada -z, d = 30, janela 70x70.
    const Camera legacy(Vector3(0, 0, 0), Vector3(0, 0, -200), Vector3(0, 1, 0),
                        30.0f, -35.0f, 35.0f, -35.0f, 35.0f);
    const Ray corner00 = legacy.generateRay(0, 0, 500, 500);
    const Vector3 expected = Vector3(-34.93f, 34.93f, -30.0f).normalized();
    require(near(corner00.direction.x, expected.x) && near(corner00.direction.y, expected.y)
            && near(corner00.direction.z, expected.z), "camera legacy reproduz o raio do pixel (0,0)");

    // zoom in: janela pela metade -> inclinacao do raio de canto cai pela metade
    Camera zoomed = legacy;
    zoomed.setFocalDistance(zoomed.focalDistance() * 1.25f);
    const Ray zoomedCorner = zoomed.generateRay(0, 0, 500, 500);
    require(near(zoomedCorner.direction.x / zoomedCorner.direction.z,
        (1.0f / 1.25f) * (corner00.direction.x / corner00.direction.z)),
        "zoom in reduz o campo de visao");

    // pick: mesma geracao de raios do render
    Renderer picker;
    auto pickName = [&](const Camera& cam, int col, int row)
    {
        HitRecord h;
        return picker.pick(assignment.scene, cam, col, row, 500, 500, h)
            ? assignment.scene.nameOf(h.objectId) : std::string("fundo");
    };
    require(pickName(legacy, 143, 431) == "cubo", "pick identifica o cubo");
    require(pickName(legacy, 250, 250) == "cone", "pick identifica o cone");
    require(pickName(legacy, 263, 146) == "esfera", "pick identifica a esfera na frente da parede (sobreposicao)");
    require(pickName(legacy, 250, 490) == "piso", "pick identifica o piso");
    // Planos sao infinitos: so um raio exatamente paralelo a eles escapa da sala.
    // Camera ortografica olhando para +z (lado aberto da sala) gera raios assim.
    Camera lookingBack(Vector3(0, 0, -100), Vector3(0, 0, 100), Vector3(0, 1, 0),
                       30.0f, -35.0f, 35.0f, -35.0f, 35.0f);
    lookingBack.setProjection(Projection::Orthographic);
    require(pickName(lookingBack, 250, 250) == "fundo", "clique no fundo devolve fundo");
    require(pickName(legacy, -1, 10) == "fundo" && pickName(legacy, 500, 10) == "fundo",
            "clique fora da imagem devolve fundo");

    Framebuffer preview(80, 80);
    renderer.render(preview, assignment.scene, legacy, assignment.light,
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
