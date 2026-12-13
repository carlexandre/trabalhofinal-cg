#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>
#include "camera/Camera.h"
#include "cena/AssignmentScene.h"
#include "geometria/Mesh.h"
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
    // ---------- cubo (classe herdada, continua valida) ----------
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
    require(!cube.intersect(Ray(Vector3(0, -130, 0), Vector3(0, 0, 1)), 0, 1000, hit),
            "intersecao atras do olho descartada");

    // ---------- malha ----------
    const Mesh box = Mesh::box(Vector3(1, 1, 1), Vector3(3, 3, 3), material);
    HitRecord meshHit;
    require(box.intersect(Ray(Vector3(2, 1.5f, 10), Vector3(0, 0, -1)), 0, 1000, meshHit)
            && near(meshHit.t, 7) && near(meshHit.normal.z, 1), "malha: face z=3 atingida");
    require(!box.intersect(Ray(Vector3(5, 1.5f, 10), Vector3(0, 0, -1)), 0, 1000, meshHit),
            "malha: raio fora nao acerta");
    require(!box.intersect(Ray(Vector3(2, 1.5f, 10), Vector3(0, 0, -1)), 0, 6.9f, meshHit),
            "malha: limite de distancia");

    // ---------- textura de madeira ----------
    Material wood(Color(), Color(), Color(), 10.0f, true);
    const Vector3 p1(-13, -150, -117), p2(-8, -150, -113);
    const Material sample = wood.at(p1);
    require(sameColor(sample.Ka, sample.Kd) && sameColor(sample.Kd, sample.Ke),
            "madeira aplicada a Ka, Kd e Ke");
    require(!sameColor(sample.Kd, wood.at(p2).Kd), "textura varia espacialmente");
    require(sameColor(sample.Kd, wood.at(Vector3(p1.x, 50, p1.z)).Kd),
            "mapeamento da madeira usa x e z");

    // ---------- cena da mesa ----------
    AssignmentScene assignment;
    auto shoot = [&](const Vector3& from, const Vector3& to, HitRecord& out) -> std::string
    {
        const Ray ray(from, to - from);
        if (!assignment.scene.closestHit(ray, 0.0f, 10000.0f, out))
            return "fundo";
        return assignment.scene.nameOf(out.objectId);
    };
    HitRecord h;
    require(shoot(Vector3(150, 300, 126), Vector3(150, 0, 126), h) == "tampo"
            && near(h.point.y, 81) && near(h.normal.y, 1), "tampo: topo em y = 81");
    require(shoot(Vector3(30, 300, 20), Vector3(30, 0, 20), h) == "piso"
            && near(h.point.y, 5), "piso fora da mesa");
    require(shoot(Vector3(400, 90, 126), Vector3(0, 90, 126), h) == "rede"
            && near(h.point.x, 187.25f), "rede atingida pelo lado");
    require(shoot(Vector3(247, 300, 126.25f), Vector3(247, 0, 126.25f), h) == "bola"
            && near(h.point.y, 85), "bola apoiada no tampo");
    require(shoot(Vector3(231.5f, 300, 170), Vector3(231.5f, 0, 170), h) == "cone",
            "cone sobre o tampo");
    require(shoot(Vector3(0, 40, 60), Vector3(300, 40, 60), h) == "perna 1"
            && near(h.point.x, 56), "perna 1");
    // raio horizontal rente ao pivo: acerta o cabo para angulos moderados da raquete
    require(shoot(Vector3(110, 82, 300), Vector3(110, 82, 0), h) == "cabo da raquete",
            "cabo da raquete");
    bool hasHead = false;
    for (int i = 0; i < 20; ++i)
        if (assignment.scene.nameOf(i) == "cabeca da raquete") hasHead = true;
    require(hasHead, "cabeca da raquete registrada na cena");

    // ---------- sombra: ponto sob o tampo recebe so a parcela ambiente ----------
    HitRecord shadow;
    shadow.point = Vector3(187, 5, 126);
    shadow.normal = Vector3(0, 1, 0);
    shadow.material = &wood;
    Renderer renderer;
    const Color shadowColor = renderer.shade(Ray(Vector3(), shadow.point), shadow,
        assignment.scene, assignment.light, assignment.ambientLight);
    require(sameColor(shadowColor, wood.at(shadow.point).Ka * assignment.ambientLight),
            "sombra do tampo conserva textura na parcela ambiente");

    // projeta o centro da bola da luz até o tampo e confere a vista de perto.
    const Vector3 ballCenter(247, 83, 126.25f);
    const Vector3 fromLightToBall = ballCenter - assignment.light.position;
    const float toTable = (81.0f - assignment.light.position.y) / fromLightToBall.y;
    const Vector3 ballShadowPoint = assignment.light.position + fromLightToBall * toTable;
    const Vector3 closeEye(265, 92, 150);
    HitRecord ballShadow;
    require(shoot(closeEye, ballShadowPoint, ballShadow) == "tampo"
            && near(ballShadow.point.x, ballShadowPoint.x)
            && near(ballShadow.point.z, ballShadowPoint.z), "sombra da bola visivel na vista de perto");
    require(shoot(ballShadowPoint + Vector3(0, 0.001f, 0), assignment.light.position, h) == "bola",
            "bola bloqueia a luz sobre o tampo");
    const Ray shadowViewRay(closeEye, ballShadowPoint - closeEye);
    require(sameColor(renderer.shade(shadowViewRay, ballShadow, assignment.scene,
                                     assignment.light, assignment.ambientLight),
                      ballShadow.material->Ka * assignment.ambientLight),
            "sombra da bola recebe apenas a luz ambiente");

    // ---------- camera ----------
    const Camera legacy(Vector3(0, 0, 0), Vector3(0, 0, -200), Vector3(0, 1, 0),
                        30.0f, -35.0f, 35.0f, -35.0f, 35.0f);
    const Ray corner00 = legacy.generateRay(0, 0, 500, 500);
    const Vector3 expected = Vector3(-34.93f, 34.93f, -30.0f).normalized();
    require(near(corner00.direction.x, expected.x) && near(corner00.direction.y, expected.y)
            && near(corner00.direction.z, expected.z), "camera legacy reproduz o raio do pixel (0,0)");

    Camera zoomed = legacy;
    zoomed.setFocalDistance(zoomed.focalDistance() * 1.25f);
    const Ray zoomedCorner = zoomed.generateRay(0, 0, 500, 500);
    require(near(zoomedCorner.direction.x / zoomedCorner.direction.z,
        (1.0f / 1.25f) * (corner00.direction.x / corner00.direction.z)),
        "zoom in reduz o campo de visao");

    // mesmas cameras dos presets 1 a 4 do main.cpp
    const Camera views[4] = {
        Camera(Vector3(187, 150, 330), Vector3(187, 80, 126), Vector3(187, 151, 330), 30, -35, 35, -35, 35),
        Camera(Vector3(390, 140, 320), Vector3(187, 80, 126), Vector3(390, 141, 320), 30, -35, 35, -35, 35),
        Camera(Vector3(265, 92, 150), Vector3(247, 83, 126), Vector3(265, 93, 150), 30, -35, 35, -35, 35),
        Camera(Vector3(420, 110, 126), Vector3(187, 80, 126), Vector3(420, 111, 126), 30, -35, 35, -35, 35)};

    // ---------- primeiro octante: todo ponto visivel tem x, y, z > 0 ----------
    for (const Camera& view : views)
        for (int row = 0; row < 500; row += 10)
            for (int col = 0; col < 500; col += 10)
            {
                HitRecord p;
                if (assignment.scene.closestHit(view.generateRay(col, row, 500, 500), 0.0f, 1.0e6f, p))
                    require(p.point.x > 0 && p.point.y > 0 && p.point.z > 0,
                            "toda a geometria visivel no primeiro octante");
            }

    // ---------- pick ----------
    Renderer picker;
    auto pickName = [&](const Camera& cam, int col, int row)
    {
        HitRecord ph;
        return picker.pick(assignment.scene, cam, col, row, 500, 500, ph)
            ? assignment.scene.nameOf(ph.objectId) : std::string("fundo");
    };
    require(pickName(views[2], 249, 250) == "bola", "pick identifica a bola (sobreposta ao tampo)");
    require(pickName(views[2], 250, 450) == "tampo", "pick identifica o tampo");
    require(pickName(views[2], 100, 190) == "rede", "pick identifica a rede");
    require(pickName(views[2], 400, 100) == "fundo", "clique no fundo devolve fundo");
    require(pickName(views[3], 200, 240) == "rede", "pick da rede de frente");
    require(pickName(views[3], 250, 275) == "tampo", "pick do tampo de frente");
    require(pickName(views[3], 250, 480) == "piso", "pick identifica o piso");
    require(pickName(views[3], 123, 350).rfind("perna", 0) == 0, "pick identifica uma perna");
    require(pickName(legacy, -1, 10) == "fundo" && pickName(legacy, 500, 10) == "fundo",
            "clique fora da imagem devolve fundo");

    // ---------- imagem ----------
    Framebuffer preview(80, 80);
    renderer.render(preview, assignment.scene, views[0], assignment.light,
                    assignment.ambientLight, Color(1, 0, 1));
    int blue = 0, woodPixels = 0;
    for (int i = 0; i < 80 * 80; ++i)
    {
        const auto* rgb = preview.data() + 3 * i;
        if (rgb[2] > 2 * rgb[0] && rgb[2] > rgb[1]) ++blue;
        if (rgb[0] > rgb[1] && rgb[1] > rgb[2] && rgb[0] > 2 * rgb[2]) ++woodPixels;
    }
    require(blue > 100 && woodPixels > 100, "imagem renderizada contem tampo e piso de madeira");

    // os controles alteram os objetos já registrados na cena.
    assignment.setRacketRotation(0.0f, AssignmentScene::RacketAxis::Z);
    require(shoot(Vector3(110, 98.5f, 300), Vector3(110, 98.5f, 0), h) == "cabeca da raquete",
            "angulo zero deixa a raquete na vertical");
    assignment.setRacketRotation(30.0f, AssignmentScene::RacketAxis::Z);
    const Vector3 headRayOrigin(101.25f, 96.16f, 300.0f);
    const Vector3 headRayTarget(101.25f, 96.16f, 0.0f);
    require(shoot(headRayOrigin, headRayTarget, h) == "cabeca da raquete",
            "controle de angulo gira a raquete no eixo z");
    const float headZ = h.point.z;
    assignment.setRacketRotation(30.0f, AssignmentScene::RacketAxis::Inclined);
    require(shoot(headRayOrigin, headRayTarget, h) == "cabeca da raquete" && h.point.z > headZ + 1.0f,
            "eixo inclinado muda a profundidade da raquete");

    assignment.setRacketRotation(0.0f, AssignmentScene::RacketAxis::Z);
    assignment.setRacketYaw(90.0f);
    require(shoot(Vector3(0, 98.5f, 126.25f), Vector3(150, 98.5f, 126.25f), h) == "cabeca da raquete"
            && near(h.point.x, 109.5f) && near(h.normal.x, -1.0f),
            "giro em y deixa a face da raquete paralela a rede");

    assignment.setBall(AssignmentScene::BallSide::Left, 6.0f);
    require(shoot(Vector3(147, 300, 126.25f), Vector3(147, 0, 126.25f), h) == "bola"
            && near(h.point.y, 93.0f), "bola maior apoiada no lado esquerdo");
    require(shoot(Vector3(247, 300, 126.25f), Vector3(247, 0, 126.25f), h) == "tampo",
            "bola deixa livre a posicao anterior");
    assignment.setBall(AssignmentScene::BallSide::Right, 1.0f);
    require(shoot(Vector3(247, 300, 126.25f), Vector3(247, 0, 126.25f), h) == "bola"
            && near(h.point.y, 83.0f), "bola menor apoiada no lado direito");
    std::cout << "Todos os testes passaram.\n";
}
