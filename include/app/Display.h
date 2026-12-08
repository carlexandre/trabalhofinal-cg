#pragma once

#include <functional>
#include "renderizacao/Framebuffer.h"

class Display
{
public:
    struct Callbacks
    {
        // clique esquerdo, ja convertido para pixel (col, row) da imagem
        std::function<void(int col, int row)> onClick;
        // tecla pressionada (GLFW_KEY_*); o main re-renderiza se precisar
        std::function<void(int key)> onKey;
    };

    static void show(const Framebuffer& framebuffer, const char* titulo,
                     const Callbacks& callbacks = Callbacks());
};