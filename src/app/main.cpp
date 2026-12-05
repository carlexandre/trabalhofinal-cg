#include <exception>
#include <iostream>
#include <string>
#include "cena/AssignmentScene.h"
#include "app/Display.h"
#include "renderizacao/Renderer.h"

int main(int argc, char* argv[])
{
    try
    {
        if (argc != 1 && (argc != 3 || std::string(argv[1]) != "--export"))
        {
            std::cerr << "Uso: Tarefa5.exe [--export imagem.bmp]\n";
            return 1;
        }
        AssignmentScene assignment;
        Framebuffer framebuffer(500, 500);
        Renderer renderer;
        renderer.render(framebuffer, assignment.scene, assignment.light,
                        assignment.ambientLight, Color::fromRGB(100, 100, 100));
        if (argc == 3)
        {
            framebuffer.saveBmp(argv[2]);
            std::cout << "Imagem salva: " << argv[2] << '\n';
        }
        else
        {
            std::cout << "Tarefa 5: cena pronta. ESC para sair.\n";
            Display::show(framebuffer, "Tarefa 5 - Cena com textura e cubo");
        }
    }
    catch (const std::exception& error)
    {
        std::cerr << "ERRO: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
