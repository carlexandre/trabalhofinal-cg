#pragma once
#include "geometria/Cone.h"
#include "geometria/Cube.h"      // mantido: tests/testes.cpp ainda usa Cube
#include "geometria/Cylinder.h"
#include "geometria/Mesh.h"
#include "geometria/Plane.h"     // mantido pelo mesmo motivo
#include "geometria/Sphere.h"
#include "renderizacao/PointLight.h"
#include "cena/Scene.h"
#include "transformacoes/RotatedObject.h"

// Mantém as formas e suas rotações vivas enquanto a cena guarda referências a elas.
// A ordem de declaração importa: cada RotatedObject referencia uma forma declarada antes.
class AssignmentScene
{
private:
    Mesh floor_, tabletop_, net_;
    Cylinder leg1_, leg2_, leg3_, leg4_;
    Cylinder handle_, racketHead_;
    Cone cone_;
    Sphere ball_;
    // Cabo e cabeça compartilham pivô, ângulo e eixo: giram como uma peça só.
    RotatedObject rotatedHandle_, rotatedHead_;

public:
    AssignmentScene();
    AssignmentScene(const AssignmentScene&) = delete;
    AssignmentScene& operator=(const AssignmentScene&) = delete;
    Scene scene;
    // carlos: mova esta fonte e observe a sombra da bola sobre o tampo.
    PointLight light{Vector3(330, 100, 60), Color(0.7f, 0.7f, 0.7f)};
    Color ambientLight{0.3f, 0.3f, 0.3f};
};