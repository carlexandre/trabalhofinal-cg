#include "cena/AssignmentScene.h"

#include <cmath>
#include <stdexcept>

namespace
{
// ---------- medidas (1 unidade = 1 cm; Y vertical) ----------
constexpr float tableMinX = 50.0f,  tableMaxX = 324.0f;   // 274 de comprimento
constexpr float tableMinZ = 50.0f,  tableMaxZ = 202.5f;   // 152,5 de largura
constexpr float floorTopY = 5.0f;
constexpr float legHeight = 73.0f, legRadius = 4.0f, legInset = 10.0f;
constexpr float tableThickness = 3.0f;
constexpr float tableTopY = floorTopY + legHeight + tableThickness;  // 81
constexpr float netX = (tableMinX + tableMaxX) / 2.0f;               // 187
constexpr float centerZ = (tableMinZ + tableMaxZ) / 2.0f;
constexpr float netHeight = 15.25f, netOverhang = 15.25f;

// ---------- raquete: pivô na base do cabo ----------
const Vector3 racketPivot(110.0f, tableTopY, centerZ);
constexpr float handleLength = 10.0f, handleRadius = 1.5f;
constexpr float headRadius = 7.5f, headThickness = 1.0f;

const Vector3 up(0.0f, 1.0f, 0.0f);

Vector3 racketAxisDirection(AssignmentScene::RacketAxis axis)
{
    return axis == AssignmentScene::RacketAxis::Z
        ? Vector3(0.0f, 0.0f, 1.0f)
        : Vector3(0.3f, 0.0f, 1.0f);
}

Vector3 ballCenter(AssignmentScene::BallSide side, float radius)
{
    const float x = netX + (side == AssignmentScene::BallSide::Left ? -40.0f : 60.0f);
    // a altura do centro acompanha o raio para manter a bola apoiada.
    return Vector3(x, tableTopY + radius, centerZ);
}

// ---------- materiais (carlos ajusta os coeficientes) ----------
Material wood()      { return Material(Color(), Color(), Color(), 10.0f, true); }
Material tablePlastic() { return Material(Color(0.05f, 0.25f, 0.60f), Color(0.30f, 0.30f, 0.30f),
                                          Color(0.05f, 0.25f, 0.60f), 30.0f); }
Material netCloth()  { return Material(Color(0.90f, 0.90f, 0.90f), Color(0.10f, 0.10f, 0.10f),
                                       Color(0.90f, 0.90f, 0.90f), 5.0f); }
Material metal()     { return Material(Color(0.55f, 0.55f, 0.60f), Color(0.90f, 0.90f, 0.90f),
                                       Color(0.30f, 0.30f, 0.33f), 60.0f); }
Material rubber()    { return Material(Color(0.75f, 0.05f, 0.05f), Color(0.05f, 0.05f, 0.05f),
                                       Color(0.75f, 0.05f, 0.05f), 3.0f); }
Material ballPlastic() { return Material(Color(1.00f, 0.55f, 0.10f), Color(0.60f, 0.60f, 0.60f),
                                         Color(0.60f, 0.33f, 0.06f), 40.0f); }
Material marker()    { return Material(Color(0.0f, 1.0f, 0.498f), Color(0.2f, 0.2f, 0.2f),
                                       Color(0.0f, 1.0f, 0.498f), 10.0f); }
}

// caio: os construtores posicionam as peças da cena.
AssignmentScene::AssignmentScene()
    : floor_(Mesh::box(Vector3(10, 1, 10), Vector3(400, floorTopY, 300), wood())),
      tabletop_(Mesh::box(Vector3(tableMinX, tableTopY - tableThickness, tableMinZ),
                          Vector3(tableMaxX, tableTopY, tableMaxZ), tablePlastic())),
      net_(Mesh::box(Vector3(netX - 0.25f, tableTopY, tableMinZ - netOverhang),
                     Vector3(netX + 0.25f, tableTopY + netHeight, tableMaxZ + netOverhang),
                     netCloth())),
      leg1_(Vector3(tableMinX + legInset, floorTopY, tableMinZ + legInset), up, legRadius, legHeight, metal()),
      leg2_(Vector3(tableMaxX - legInset, floorTopY, tableMinZ + legInset), up, legRadius, legHeight, metal()),
      leg3_(Vector3(tableMinX + legInset, floorTopY, tableMaxZ - legInset), up, legRadius, legHeight, metal()),
      leg4_(Vector3(tableMaxX - legInset, floorTopY, tableMaxZ - legInset), up, legRadius, legHeight, metal()),
      handle_(racketPivot, up, handleRadius, handleLength, wood()),
      // disco achatado: eixo em z, apoiado no topo do cabo
      racketHead_(Vector3(racketPivot.x, racketPivot.y + handleLength + headRadius,
                          racketPivot.z - headThickness / 2.0f),
                  Vector3(0, 0, 1), headRadius, headThickness, rubber()),
      cone_(Vector3(230.0f, tableTopY, 170.0f), up, 3.0f, 8.0f, marker()),
      ball_(ballCenter(ballSide_, ballRadius_), ballRadius_, ballPlastic()),
      rotatedHandle_(handle_, racketPivot, racketAngleDegrees_, racketAxisDirection(racketAxis_)),
      rotatedHead_(racketHead_, racketPivot, racketAngleDegrees_, racketAxisDirection(racketAxis_)),
      facingHandle_(rotatedHandle_, racketPivot, racketYawDegrees_, up),
      facingHead_(rotatedHead_, racketPivot, racketYawDegrees_, up)
{
    scene.add(floor_, "piso");
    scene.add(tabletop_, "tampo");
    scene.add(net_, "rede");
    scene.add(leg1_, "perna 1");
    scene.add(leg2_, "perna 2");
    scene.add(leg3_, "perna 3");
    scene.add(leg4_, "perna 4");
    scene.add(facingHandle_, "cabo da raquete");
    scene.add(facingHead_, "cabeca da raquete");
    scene.add(cone_, "cone");
    scene.add(ball_, "bola");
}

void AssignmentScene::setRacketRotation(float angleDegrees, RacketAxis axis)
{
    const Vector3 direction = racketAxisDirection(axis);
    // a mesma rotação mantém o cabo e a cabeça ligados.
    rotatedHandle_.setRotation(angleDegrees, direction);
    rotatedHead_.setRotation(angleDegrees, direction);
    racketAngleDegrees_ = angleDegrees;
    racketAxis_ = axis;
}

void AssignmentScene::setRacketYaw(float angleDegrees)
{
    // aplica o giro em y depois da inclinação, usando o mesmo pivô.
    facingHandle_.setRotation(angleDegrees, up);
    facingHead_.setRotation(angleDegrees, up);
    racketYawDegrees_ = angleDegrees;
}

void AssignmentScene::setBall(BallSide side, float radius)
{
    if (!std::isfinite(radius) || radius < minBallRadius || radius > maxBallRadius)
        throw std::invalid_argument("o raio da bola deve ficar entre 1 e 6 cm");

    // atualiza a esfera já registrada para preservar o pick e os raios de sombra.
    ball_.setGeometry(ballCenter(side, radius), radius);
    ballSide_ = side;
    ballRadius_ = radius;
}
