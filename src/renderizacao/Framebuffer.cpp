#include "renderizacao/Framebuffer.h"

#include <cstddef>
#include <fstream>
#include <stdexcept>

Framebuffer::Framebuffer(int largura, int altura)
    : largura_(largura),
      altura_(altura),
      pixels_(static_cast<std::size_t>(largura * altura * 3), 0)
{
}

int Framebuffer::width() const
{
    return largura_;
}

int Framebuffer::height() const
{
    return altura_;
}

void Framebuffer::setPixel(int x, int y, const Color& color)
{
    if (x < 0 || x >= largura_ || y < 0 || y >= altura_)
    {
        return;
    }

    const Color limitada = color.clamped();
    const std::size_t indice = static_cast<std::size_t>((y * largura_ + x) * 3);
    pixels_[indice] = static_cast<std::uint8_t>(255.0f * limitada.r);
    pixels_[indice + 1] = static_cast<std::uint8_t>(255.0f * limitada.g);
    pixels_[indice + 2] = static_cast<std::uint8_t>(255.0f * limitada.b);
}

const std::uint8_t* Framebuffer::data() const
{
    return pixels_.data();
}

void Framebuffer::saveBmp(const std::string& path) const
{
    std::ofstream out(path, std::ios::binary);
    if (!out)
        throw std::runtime_error("Nao foi possivel criar o arquivo BMP.");
    auto write16 = [&](std::uint16_t value)
    {
        for (int i = 0; i < 2; ++i) out.put(static_cast<char>((value >> (8 * i)) & 255));
    };
    auto write32 = [&](std::uint32_t value)
    {
        for (int i = 0; i < 4; ++i) out.put(static_cast<char>((value >> (8 * i)) & 255));
    };
    const auto rowBytes = static_cast<std::uint32_t>((largura_ * 3 + 3) & ~3);
    const auto imageBytes = rowBytes * static_cast<std::uint32_t>(altura_);
    out.put('B'); out.put('M');
    write32(54 + imageBytes); write32(0); write32(54);
    write32(40); write32(static_cast<std::uint32_t>(largura_));
    write32(static_cast<std::uint32_t>(altura_));
    write16(1); write16(24); write32(0); write32(imageBytes);
    write32(2835); write32(2835); write32(0); write32(0);
    for (int y = altura_ - 1; y >= 0; --y)
    {
        for (int x = 0; x < largura_; ++x)
        {
            const auto index = static_cast<std::size_t>((y * largura_ + x) * 3);
            out.put(static_cast<char>(pixels_[index + 2]));
            out.put(static_cast<char>(pixels_[index + 1]));
            out.put(static_cast<char>(pixels_[index]));
        }
        for (std::uint32_t i = static_cast<std::uint32_t>(largura_ * 3); i < rowBytes; ++i)
            out.put(0);
    }
    if (!out)
        throw std::runtime_error("Falha ao escrever a imagem BMP.");
}
