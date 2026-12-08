#include "matematica/Vector3.h"

#include <cmath>

Vector3::Vector3() : x(0.0f), y(0.0f), z(0.0f)
{
}

Vector3::Vector3(float xValor, float yValor, float zValor)
    : x(xValor), y(yValor), z(zValor)
{
}

float Vector3::length() const
{
    return std::sqrt(x * x + y * y + z * z);
}

Vector3 Vector3::normalized() const
{
    const float comprimento = length();
    return comprimento < 1.0e-8f ? Vector3() : *this / comprimento;
}

float Vector3::dot(const Vector3& outro) const
{
    return x * outro.x + y * outro.y + z * outro.z;
}

Vector3 Vector3::cross(const Vector3& outro) const {
    return {y*outro.z - z*outro.y,  z*outro.x - x*outro.z,  x*outro.y - y*outro.x};
}

Vector3 Vector3::operator+(const Vector3& outro) const
{
    return {x + outro.x, y + outro.y, z + outro.z};
}

Vector3 Vector3::operator-(const Vector3& outro) const
{
    return {x - outro.x, y - outro.y, z - outro.z};
}

Vector3 Vector3::operator-() const
{
    return {-x, -y, -z};
}

Vector3 Vector3::operator*(float escalar) const
{
    return {x * escalar, y * escalar, z * escalar};
}

Vector3 Vector3::operator/(float escalar) const
{
    return {x / escalar, y / escalar, z / escalar};
}

Vector3 operator*(float escalar, const Vector3& vetor)
{
    return vetor * escalar;
}
