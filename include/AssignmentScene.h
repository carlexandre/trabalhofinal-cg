#pragma once
#include "Cone.h"
#include "Cube.h"
#include "Cylinder.h"
#include "Plane.h"
#include "PointLight.h"
#include "Scene.h"
#include "Sphere.h"

// Mantem os nove objetos vivos enquanto Scene guarda referencias a eles.
class AssignmentScene
{
private:
    Plane floor_, right_, front_, left_, ceiling_;
    Cylinder cylinder_;
    Cone cone_;
    Cube cube_;
    Sphere sphere_;

public:
    AssignmentScene();
    AssignmentScene(const AssignmentScene&) = delete;
    AssignmentScene& operator=(const AssignmentScene&) = delete;
    Scene scene;
    // Carlos — mova esta fonte e observe como a sombra se desloca na superfície iluminada.
    PointLight light{Vector3(-100, 140, -20), Color(0.7f, 0.7f, 0.7f)};
    Color ambientLight{0.3f, 0.3f, 0.3f};
};
