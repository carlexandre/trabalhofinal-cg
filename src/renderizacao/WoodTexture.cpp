#include "renderizacao/WoodTexture.h"
#include <cmath>

namespace
{
float positiveModulo(float value, float period)
{
    return value - period * std::floor(value / period);
}
}

Color WoodTexture::sample(const Vector3& point)
{
    constexpr float width = 20.0f;
    constexpr float length = 120.0f;
    const float plank = std::floor(point.x / width);
    const float across = positiveModulo(point.x, width);
    const float along = positiveModulo(point.z + positiveModulo(plank, 2.0f) * 60.0f, length);

    // Juntas estreitas entre tabuas; funciona tambem para x e z negativos.
    if (across < 0.18f || along < 0.18f)
        return Color(0.19f, 0.095f, 0.035f);

    const float phase = across * 3.5f + 0.8f * std::sin(point.z * 0.035f + plank);
    const float grain = 0.5f + 0.5f * std::sin(phase);
    const float fineGrain = 0.5f + 0.5f * std::sin(phase * 3.1f);
    const float variation = 0.5f + 0.5f * std::sin(plank * 7.13f);
    const float blend = 0.12f + 0.52f * grain + 0.16f * fineGrain + 0.12f * variation;
    const Color dark(0.30f, 0.13f, 0.045f);
    const Color light(0.72f, 0.46f, 0.22f);
    return dark * (1.0f - blend) + light * blend;
}
