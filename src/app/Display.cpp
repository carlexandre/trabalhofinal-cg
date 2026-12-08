#define GL_SILENCE_DEPRECATION

#include "app/Display.h"

#include <GLFW/glfw3.h>

#include <cstddef>
#include <stdexcept>
#include <vector>

void Display::show(const Framebuffer& framebuffer, const char* titulo, const Callbacks& callbacks)
{
    if (!glfwInit())
    {
        throw std::runtime_error("Nao foi possivel inicializar o GLFW.");
    }

    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
    GLFWwindow* janela = glfwCreateWindow(
        framebuffer.width(), framebuffer.height(), titulo, nullptr, nullptr);

    if (janela == nullptr)
    {
        glfwTerminate();
        throw std::runtime_error("Nao foi possivel criar a janela grafica.");
    }

    glfwMakeContextCurrent(janela);
    glfwSwapInterval(1);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0.0, framebuffer.width(), framebuffer.height(), 0.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Teclas monitoradas e estado anterior (para detectar so o momento do aperto).
    const std::vector<int> watchedKeys = {GLFW_KEY_Z, GLFW_KEY_X, GLFW_KEY_1, GLFW_KEY_2,
                                          GLFW_KEY_3, GLFW_KEY_4, GLFW_KEY_5, GLFW_KEY_O,
                                          GLFW_KEY_P, GLFW_KEY_B};
    std::vector<bool> keyWasDown(watchedKeys.size(), false);
    bool mouseWasDown = false;

    while (!glfwWindowShouldClose(janela))
    {
        int larguraReal = 0;
        int alturaReal = 0;
        glfwGetFramebufferSize(janela, &larguraReal, &alturaReal);
        glViewport(0, 0, larguraReal, alturaReal);
        glClear(GL_COLOR_BUFFER_BIT);

        const float escalaX = static_cast<float>(larguraReal) / framebuffer.width();
        const float escalaY = static_cast<float>(alturaReal) / framebuffer.height();
        glRasterPos2i(0, 0);
        glPixelZoom(escalaX, -escalaY);
        glDrawPixels(
            framebuffer.width(), framebuffer.height(), GL_RGB, GL_UNSIGNED_BYTE, framebuffer.data());
        glPixelZoom(1.0f, 1.0f);

        glfwSwapBuffers(janela);
        // Bianca — a janela já processa eventos. O pick precisa associar o clique ao pixel da imagem.
        glfwPollEvents();

        // --- PICK: clique esquerdo -> pixel da imagem ---
        const bool mouseDown = glfwGetMouseButton(janela, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
        if (mouseDown && !mouseWasDown && callbacks.onClick)
        {
            double mouseX = 0.0, mouseY = 0.0;
            int larguraJanela = 0, alturaJanela = 0;
            glfwGetCursorPos(janela, &mouseX, &mouseY);       // coordenadas de janela, origem no topo-esquerdo
            glfwGetWindowSize(janela, &larguraJanela, &alturaJanela);
            if (larguraJanela > 0 && alturaJanela > 0)
            {
                const int col = static_cast<int>(mouseX * framebuffer.width() / larguraJanela);
                const int row = static_cast<int>(mouseY * framebuffer.height() / alturaJanela);
                callbacks.onClick(col, row);
            }
        }
        mouseWasDown = mouseDown;

        // --- teclas (zoom, trocar camera...) ---
        for (std::size_t i = 0; i < watchedKeys.size(); ++i)
        {
            const bool down = glfwGetKey(janela, watchedKeys[i]) == GLFW_PRESS;
            if (down && !keyWasDown[i] && callbacks.onKey)
                callbacks.onKey(watchedKeys[i]);  // main re-renderiza no proprio framebuffer
            keyWasDown[i] = down;
        }

        if (glfwGetKey(janela, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            glfwSetWindowShouldClose(janela, GLFW_TRUE);
        }
    }

    glfwDestroyWindow(janela);
    glfwTerminate();
}
