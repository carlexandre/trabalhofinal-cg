#include "AssignmentScene.h"

namespace
{
// Carlos — ajuste aqui a resposta dos materiais à luz. Hoje os três coeficientes recebem a mesma cor.
Material uniform(const Color& color)
{
    // O enunciado nao define m; preservamos m=10 da tarefa anterior.
    return Material(color, color, color, 10.0f);
}
}

// Caio — os construtores abaixo posicionam as peças. Monte aqui a cena final no primeiro octante.
AssignmentScene::AssignmentScene()
    : floor_(Vector3(0, -150, 0), Vector3(0, 1, 0),
             Material(Color(), Color(), Color(), 10.0f, true)),
      right_(Vector3(200, -150, 0), Vector3(-1, 0, 0),
             uniform(Color(0.686f, 0.933f, 0.933f))),
      front_(Vector3(200, -150, -400), Vector3(0, 0, 1),
             uniform(Color(0.686f, 0.933f, 0.933f))),
      left_(Vector3(-200, -150, 0), Vector3(1, 0, 0),
            uniform(Color(0.686f, 0.933f, 0.933f))),
      ceiling_(Vector3(0, 150, 0), Vector3(0, -1, 0),
               uniform(Color(0.933f, 0.933f, 0.933f))),
      cylinder_(Vector3(0, -150, -200), Vector3(0, 1, 0), 5.0f, 90.0f,
                uniform(Color(0.824f, 0.706f, 0.549f))),
      cone_(Vector3(0, -60, -200), Vector3(0, 1, 0), 90.0f, 150.0f,
            uniform(Color(0.0f, 1.0f, 0.498f))),
      cube_(Vector3(0, -150, -165), 40.0f,
            uniform(Color(1.0f, 0.078f, 0.576f))),
      sphere_(Vector3(0, 95, -200), 5.0f,
              uniform(Color(0.854f, 0.647f, 0.125f)))
{
    scene.add(floor_);
    scene.add(right_);
    scene.add(front_);
    scene.add(left_);
    scene.add(ceiling_);
    scene.add(cylinder_);
    scene.add(cone_);
    scene.add(cube_);
    scene.add(sphere_);
}
