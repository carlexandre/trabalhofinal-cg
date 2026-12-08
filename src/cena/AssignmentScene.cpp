#include "cena/AssignmentScene.h"

namespace
{
// carlos: ajuste aqui os três coeficientes de resposta do material à luz.
Material uniform(const Color& color)
{
    // o expoente de brilho usa o valor 10 da tarefa anterior.
    return Material(color, color, color, 10.0f);
}
}

// caio: os construtores posicionam as peças da cena.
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
      cube_(Vector3(-80, -150, -160), 30.0f, // (largura, altura, profundidade), tamanho
            uniform(Color(1.0f, 0.078f, 0.576f)), 0.0f),
      sphere_(Vector3(10, 95, -200), 5.0f,
              Material(
                  Color(0.85f, 0.85f, 0.85f),  // cor difusa
                  Color(0.70f, 0.70f, 0.70f),  // intensidade do reflexo especular
                  Color(0.25f, 0.25f, 0.25f),  // resposta à luz ambiente
                  8.0f)),                     // concentração do brilho,
      
      // os argumentos são objeto, pivô (indica por onde o eixo passa), ângulo em graus e direção do eixo.
      // quatérnio é uma forma de representar uma rotação em 3D usando quatro números
      rotatedFloor_(floor_, Vector3(0, -150, 0), 0.0f),
      rotatedRight_(right_, Vector3(200, -150, 0), 0.0f),
      rotatedFront_(front_, Vector3(200, -150, -400), 0.0f),
      rotatedLeft_(left_, Vector3(-200, -150, 0), 0.0f),
      rotatedCeiling_(ceiling_, Vector3(0, 150, 0), 0.0f),
      rotatedCylinder_(cylinder_, Vector3(0, -150, -200), 0.0f),
      rotatedCone_(cone_, Vector3(0, -60, -200), 0.0f),
      rotatedCube_(cube_, cube_.center(), 45.0f, Vector3(0, 1, 0)),
      // o pivô deslocado torna visível a órbita da esfera em um eixo inclinado.
      rotatedSphere_(sphere_, Vector3(10, 75, -200), 30.0f, Vector3(1, 1, 0))
{
    scene.add(rotatedFloor_, "piso");
    scene.add(rotatedRight_, "parede direita");
    scene.add(rotatedFront_, "parede do fundo");
    scene.add(rotatedLeft_, "parede esquerda");
    scene.add(rotatedCeiling_, "teto");
    scene.add(rotatedCylinder_, "cilindro");
    scene.add(rotatedCone_, "cone");
    scene.add(rotatedCube_, "cubo");
    scene.add(rotatedSphere_, "esfera");
}
