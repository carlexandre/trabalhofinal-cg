#define GL_SILENCE_DEPRECATION

#include "app/Display.h"

#include <GLFW/glfw3.h>

#include <stdexcept>

void Display::show(const Framebuffer& framebuffer, const char* titulo)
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

        if (glfwGetKey(janela, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            glfwSetWindowShouldClose(janela, GLFW_TRUE);
        }
    }

    glfwDestroyWindow(janela);
    glfwTerminate();
}
