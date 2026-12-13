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

// mantém as formas e suas rotações vivas enquanto a cena guarda referências a elas.
class AssignmentScene
{
public:
    enum class RacketAxis { Z, Inclined };
    enum class BallSide { Left, Right };

    static constexpr float minBallRadius = 1.0f;
    static constexpr float maxBallRadius = 6.0f;

    AssignmentScene();
    AssignmentScene(const AssignmentScene&) = delete;
    AssignmentScene& operator=(const AssignmentScene&) = delete;

    float racketAngle() const { return racketAngleDegrees_; }
    RacketAxis racketAxis() const { return racketAxis_; }
    void setRacketRotation(float angleDegrees, RacketAxis axis);
    float racketYaw() const { return racketYawDegrees_; }
    void setRacketYaw(float angleDegrees);

    BallSide ballSide() const { return ballSide_; }
    float ballRadius() const { return ballRadius_; }
    void setBall(BallSide side, float radius);

private:
    float racketAngleDegrees_ = 25.0f;
    RacketAxis racketAxis_ = RacketAxis::Inclined;
    float racketYawDegrees_ = 0.0f;
    BallSide ballSide_ = BallSide::Right;
    float ballRadius_ = 2.0f;

    Mesh floor_, tabletop_, net_;
    Cylinder leg1_, leg2_, leg3_, leg4_;
    Cylinder handle_, racketHead_;
    Cone cone_;
    Sphere ball_;
    // cabo e cabeça usam o mesmo pivô para girar juntos.
    RotatedObject rotatedHandle_, rotatedHead_;
    RotatedObject facingHandle_, facingHead_;

public:
    Scene scene;
    // carlos: mova esta fonte e observe a sombra da bola sobre o tampo.
    PointLight light{Vector3(330, 170, 60), Color(0.7f, 0.7f, 0.7f)};
    Color ambientLight{0.3f, 0.3f, 0.3f};
};
