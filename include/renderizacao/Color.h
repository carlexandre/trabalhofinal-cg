#pragma once

class Color
{
public:
    float r;
    float g;
    float b;

    Color();
    Color(float vermelho, float verde, float azul);

    static Color fromRGB(int vermelho, int verde, int azul);
    Color clamped() const;
    Color operator+(const Color& outra) const;
    Color operator*(const Color& outra) const;
    Color operator*(float escalar) const;
};
