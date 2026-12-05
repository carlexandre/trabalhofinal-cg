#pragma once
#include "Cone.h"
#include "Cube.h"
#include "Cylinder.h"
#include "Plane.h"
#include "PointLight.h"
#include "Scene.h"
#include "Sphere.h"
#include "RotatedObject.h"

// mantém as formas e suas rotações vivas enquanto a cena guarda referências a elas.
class AssignmentScene
{
private:
    Plane floor_, right_, front_, left_, ceiling_;
    Cylinder cylinder_;
    Cone cone_;
    Cube cube_;
    Sphere sphere_;
    RotatedObject rotatedFloor_, rotatedRight_, rotatedFront_, rotatedLeft_, rotatedCeiling_;
    RotatedObject rotatedCylinder_, rotatedCone_, rotatedCube_, rotatedSphere_;

public:
    AssignmentScene();
    AssignmentScene(const AssignmentScene&) = delete;
    AssignmentScene& operator=(const AssignmentScene&) = delete;
    Scene scene;
    // carlos: mova esta fonte e observe como a sombra se desloca na superfície iluminada.
    PointLight light{Vector3(-100, 140, -20), Color(0.7f, 0.7f, 0.7f)};
    Color ambientLight{0.3f, 0.3f, 0.3f};
};
