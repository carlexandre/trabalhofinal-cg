#include "camera/Camera.h"

#include <cmath>
#include <stdexcept>

Camera::Camera(const Vector3& eye, const Vector3& at, const Vector3& upPoint,
               float focalDistance,
               float xmin, float xmax, float ymin, float ymax)
    : eye_(eye), at_(at), upPoint_(upPoint), d_(focalDistance),
      xmin_(xmin), xmax_(xmax), ymin_(ymin), ymax_(ymax)
{
    if (!(d_ > 0.0f) || !(xmax_ > xmin_) || !(ymax_ > ymin_))
        throw std::invalid_argument("Camera: d > 0, xmax > xmin e ymax > ymin sao obrigatorios.");
    updateBasis();
}

void Camera::updateBasis()
{
    // w aponta do ponto visado PARA o olho (a camera olha para -w).
    const Vector3 toEye = eye_ - at_;
    if (toEye.length() < 1.0e-6f)
        throw std::invalid_argument("Camera: Eye e At nao podem coincidir.");
    w_ = toEye.normalized();

    // O enunciado da um Up POINT; a direcao "para cima" e UpPoint - Eye.
    const Vector3 upDirection = upPoint_ - eye_;
    const Vector3 right = upDirection.cross(w_);
    if (right.length() < 1.0e-6f)
        throw std::invalid_argument("Camera: Up point nao pode estar alinhado com a visada.");
    u_ = right.normalized();          // direita da imagem
    v_ = w_.cross(u_).normalized();   // cima da imagem, ja perpendicular a w e u
}

void Camera::setLookAt(const Vector3& eye, const Vector3& at, const Vector3& upPoint)
{
    eye_ = eye; at_ = at; upPoint_ = upPoint;
    updateBasis();
}

void Camera::setFocalDistance(float d)
{
    if (!(d > 0.0f))
        throw std::invalid_argument("Camera: a distancia focal deve ser positiva.");
    d_ = d;
}

void Camera::setWindow(float xmin, float xmax, float ymin, float ymax)
{
    if (!(xmax > xmin) || !(ymax > ymin))
        throw std::invalid_argument("Camera: janela invalida.");
    xmin_ = xmin; xmax_ = xmax; ymin_ = ymin; ymax_ = ymax;
}

void Camera::zoom(float factor)
{
    if (!(factor > 0.0f))
        throw std::invalid_argument("Camera: fator de zoom deve ser positivo.");
    // Encolher a janela em torno do seu centro = zoom in.
    const float cx = 0.5f * (xmin_ + xmax_), cy = 0.5f * (ymin_ + ymax_);
    const float hw = 0.5f * (xmax_ - xmin_) / factor;
    const float hh = 0.5f * (ymax_ - ymin_) / factor;
    xmin_ = cx - hw; xmax_ = cx + hw;
    ymin_ = cy - hh; ymax_ = cy + hh;
}

Ray Camera::generateRay(int col, int row, int nCol, int nRow) const
{
    const float dx = (xmax_ - xmin_) / static_cast<float>(nCol);
    const float dy = (ymax_ - ymin_) / static_cast<float>(nRow);
    const float x = xmin_ + dx / 2.0f + static_cast<float>(col) * dx;   // centro do pixel
    const float y = ymax_ - dy / 2.0f - static_cast<float>(row) * dy;   // linha 0 = topo

    // Ponto do pixel na janela, em coordenadas do mundo: Eye - d*w + x*u + y*v
    switch (projection_)
    {
    case Projection::Orthographic:
        return Ray(eye_ + u_ * x + v_ * y, -w_);
    case Projection::Oblique:
        return Ray(eye_ + u_ * x + v_ * y, -w_ + u_ * shearU_ + v_ * shearV_);
    case Projection::Perspective:
    default:
        return Ray(eye_, (-w_) * d_ + u_ * x + v_ * y);
    }
}
