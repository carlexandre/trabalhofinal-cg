#pragma once

#include <functional>
#include "renderizacao/Framebuffer.h"

class Display
{
public:
    // Largura (em pixels) do painel da interface, colado a direita da imagem.
    static constexpr int panelWidth = 540;
    struct Callbacks
    {
        // clique esquerdo, ja convertido para pixel (col, row) da imagem
        std::function<void(int col, int row)> onClick;
        // tecla pressionada (GLFW_KEY_*); o main re-renderiza se precisar
        std::function<void(int key)> onKey;
        // conteudo do painel: chamadas ImGui::... (sem Begin/End). Se vazio, nao ha painel.
        std::function<void()> onGui;
    };

    static void show(const Framebuffer& framebuffer, const char* titulo,
                     const Callbacks& callbacks = Callbacks());
};