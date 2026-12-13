#define GL_SILENCE_DEPRECATION

#include "app/Display.h"

#include <GLFW/glfw3.h>

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <vector>
#include <cstdio>       

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl2.h"

void Display::show(const Framebuffer& framebuffer, const char* titulo, const Callbacks& callbacks)
{
    glfwSetErrorCallback([](int code, const char* description)
{
    std::fprintf(stderr, "GLFW erro %d: %s\n", code, description);
});
    if (!glfwInit())
    {
        throw std::runtime_error("Nao foi possivel inicializar o GLFW.");
    }

    // Janela = imagem a esquerda + painel da interface a direita (se houver onGui).
    const bool temPainel = static_cast<bool>(callbacks.onGui);
    const int imagemLargura = framebuffer.width();
    const int imagemAltura = framebuffer.height();
    const int janelaLargura = imagemLargura + (temPainel ? panelWidth : 0);

    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
    GLFWwindow* janela = glfwCreateWindow(janelaLargura, imagemAltura, titulo, nullptr, nullptr);

    if (janela == nullptr)
    {
        glfwTerminate();
        throw std::runtime_error("Nao foi possivel criar a janela grafica.");
    }

    glfwMakeContextCurrent(janela);
    glfwSwapInterval(1);

    // --- Dear ImGui ---
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    ImGui::GetIO().IniFilename = nullptr;  // nao gravar imgui.ini na pasta do programa
    ImGui_ImplGlfw_InitForOpenGL(janela, true);
    ImGui_ImplOpenGL2_Init();

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0.0, janelaLargura, imagemAltura, 0.0, -1.0, 1.0);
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
        glfwPollEvents();
        int larguraReal = 0;
        int alturaReal = 0;
        glfwGetFramebufferSize(janela, &larguraReal, &alturaReal);
        glViewport(0, 0, larguraReal, alturaReal);
        glClear(GL_COLOR_BUFFER_BIT);

        //imagem do ray casting, no canto superior esquerdo
        const float escalaX = static_cast<float>(larguraReal) / janelaLargura;
        const float escalaY = static_cast<float>(alturaReal) / imagemAltura;
        glRasterPos2i(0, 0);
        glPixelZoom(escalaX, -escalaY);
        glDrawPixels(imagemLargura, imagemAltura, GL_RGB, GL_UNSIGNED_BYTE, framebuffer.data());
        glPixelZoom(1.0f, 1.0f);

        //painel da interface por cima, fixo a direita da imagem
        ImGuiIO& io = ImGui::GetIO();
        if (temPainel)
        {
            ImGui_ImplOpenGL2_NewFrame();
            ImGui_ImplGlfw_NewFrame();
            ImGui::NewFrame();

            ImGui::SetNextWindowPos(ImVec2(static_cast<float>(imagemLargura), 0.0f));
            ImGui::SetNextWindowSize(ImVec2(static_cast<float>(panelWidth),
                                            static_cast<float>(imagemAltura)));
            ImGui::Begin("Controles", nullptr,
                         ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize |
                         ImGuiWindowFlags_NoCollapse);
            callbacks.onGui();
            ImGui::End();

            ImGui::Render();
            ImGui_ImplOpenGL2_RenderDrawData(ImGui::GetDrawData());
        }

        glfwSwapBuffers(janela);

        // --- PICK: clique esquerdo -> pixel da imagem ---
        const bool mouseDown = glfwGetMouseButton(janela, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
        if (mouseDown && !mouseWasDown && callbacks.onClick && !(temPainel && io.WantCaptureMouse))
        {
            double mouseX = 0.0, mouseY = 0.0;
            int larguraJanela = 0, alturaJanela = 0;
            glfwGetCursorPos(janela, &mouseX, &mouseY);       // coordenadas de janela, origem no topo-esquerdo
            glfwGetWindowSize(janela, &larguraJanela, &alturaJanela);
            const double imagemNaJanela = larguraJanela * static_cast<double>(imagemLargura) / janelaLargura;
            if (alturaJanela > 0 && mouseX >= 0.0 && mouseX < imagemNaJanela)
            {
                const int col = static_cast<int>(mouseX * imagemLargura / imagemNaJanela);
                const int row = static_cast<int>(mouseY * imagemAltura / alturaJanela);
                callbacks.onClick(col, row);
            }
        }
        mouseWasDown = mouseDown;

        // --- teclas (zoom, trocar camera...) ---
        const bool teclado = !(temPainel && io.WantCaptureKeyboard);
        for (std::size_t i = 0; i < watchedKeys.size(); ++i)
        {
            const bool down = glfwGetKey(janela, watchedKeys[i]) == GLFW_PRESS;
            if (teclado && down && !keyWasDown[i] && callbacks.onKey)
                callbacks.onKey(watchedKeys[i]);  // main re-renderiza no proprio framebuffer
            keyWasDown[i] = down;
        }

        if (glfwGetKey(janela, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            glfwSetWindowShouldClose(janela, GLFW_TRUE);
        }
    }

    ImGui_ImplOpenGL2_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(janela);
    glfwTerminate();
}
