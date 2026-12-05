#pragma once

#include <cstdint>
#include <vector>
#include <string>

#include "renderizacao/Color.h"

class Framebuffer
{
public:
    Framebuffer(int largura, int altura);
    int width() const;
    int height() const;
    void setPixel(int x, int y, const Color& color);
    const std::uint8_t* data() const;
    void saveBmp(const std::string& path) const;

private:
    int largura_;
    int altura_;
    std::vector<std::uint8_t> pixels_;
};
