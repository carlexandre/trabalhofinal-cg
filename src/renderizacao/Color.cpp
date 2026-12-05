#include "renderizacao/Color.h"

#include <algorithm>

Color::Color() : r(0.0f), g(0.0f), b(0.0f)
{
}

Color::Color(float vermelho, float verde, float azul)
    : r(vermelho), g(verde), b(azul)
{
}

Color Color::fromRGB(int vermelho, int verde, int azul)
{
    constexpr float divisor = 255.0f;
    return {
        static_cast<float>(vermelho) / divisor,
        static_cast<float>(verde) / divisor,
        static_cast<float>(azul) / divisor};
}

Color Color::clamped() const
{
    return {
        std::clamp(r, 0.0f, 1.0f),
        std::clamp(g, 0.0f, 1.0f),
        std::clamp(b, 0.0f, 1.0f)};
}

Color Color::operator+(const Color& outra) const
{
    return {r + outra.r, g + outra.g, b + outra.b};
}

Color Color::operator*(const Color& outra) const
{
    // Produto componente a componente: equivale ao operador @ do enunciado.
    return {r * outra.r, g * outra.g, b * outra.b};
}

Color Color::operator*(float escalar) const
{
    return {r * escalar, g * escalar, b * escalar};
}
