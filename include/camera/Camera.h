#pragma once

#include "matematica/Ray.h"
#include "matematica/Vector3.h"

enum class Projection
{
    Perspective,   // raios saem do Eye (3.1)
    Orthographic,  // raios paralelos ao eixo de visada (3.2, bonus)
    Oblique        // raios paralelos, mas inclinados (3.3, bonus)
};

// Camera orientavel: Eye, At, Up point, distancia focal d e janela
// [xmin,xmax] x [ymin,ymax] medida em coordenadas de camera.
class Camera
{
public:
    Camera(const Vector3& eye, const Vector3& at, const Vector3& upPoint,
           float focalDistance,
           float xmin, float xmax, float ymin, float ymax);

    // Raio primario que passa pelo CENTRO do pixel (col, row); row 0 = topo.
    Ray generateRay(int col, int row, int nCol, int nRow) const;

    // --- alteracao dos parametros (cada setter refaz a base u, v, w) ---
    void setLookAt(const Vector3& eye, const Vector3& at, const Vector3& upPoint);
    void setFocalDistance(float d);
    void setWindow(float xmin, float xmax, float ymin, float ymax);
    void setProjection(Projection projection) { projection_ = projection; }
    void setObliqueShear(float shearU, float shearV) { shearU_ = shearU; shearV_ = shearV; }
    float getFocalDistance();
    const Vector3& eye() const { return eye_; }
    const Vector3& at() const { return at_; }
    const Vector3& upPoint() const { return upPoint_; }
    float focalDistance() const { return d_; }
    float xmin() const { return xmin_; }
    float xmax() const { return xmax_; }
    float ymin() const { return ymin_; }
    float ymax() const { return ymax_; }
    Projection projection() const { return projection_; }

private:
    void updateBasis();

    Vector3 eye_, at_, upPoint_;
    Vector3 u_, v_, w_;          // base ortonormal da camera
    float d_;
    float xmin_, xmax_, ymin_, ymax_;
    Projection projection_ = Projection::Perspective;
    float shearU_ = 0.0f, shearV_ = 0.0f;
};
