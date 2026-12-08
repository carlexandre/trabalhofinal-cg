#include <exception>
#include <iostream>
#include <string>
#include <GLFW/glfw3.h>
#include "camera/Camera.h"
#include "cena/AssignmentScene.h"
#include "app/Display.h"
#include "renderizacao/Renderer.h"

namespace
{
// Bianca: cada preset e um conjunto Eye / At / Up point + distancia focal + janela.
// Ajuste os numeros aqui quando a mesa final do Caio estiver pronta.
void applyPreset(Camera& camera, int preset)
{
    camera.setProjection(Projection::Perspective);
    camera.setFocalDistance(30.0f);
    camera.setWindow(-35.0f, 35.0f, -35.0f, 35.0f);
    switch (preset)
    {
    case 1:  // frontal: 1 ponto de fuga (eixo de visada paralelo a z)
        camera.setLookAt(Vector3(0, 0, 0), Vector3(0, 0, -200), Vector3(0, 1, 0));
        break;
    case 2:  // 2 pontos de fuga: visada horizontal girada em Y, verticais continuam paralelas
        camera.setLookAt(Vector3(150, -50, 100), Vector3(0, -50, -200), Vector3(150, -49, 100));
        break;
    case 3:  // 3 pontos de fuga: visada inclinada para baixo tambem
        camera.setLookAt(Vector3(150, 100, 100), Vector3(0, -100, -200), Vector3(150, 101, 100));
        break;
    case 4:  // vista lateral
        camera.setLookAt(Vector3(-150, -50, -200), Vector3(0, -100, -200), Vector3(-150, -49, -200));
        break;
    default:
        break;
    }
}
}

int main(int argc, char* argv[])
{
    try
    {
        const bool exporting = argc >= 3 && std::string(argv[1]) == "--export";
        if (argc != 1 && !(exporting && (argc == 3 || argc == 4)))
        {
            std::cerr << "Uso: Tarefa5.exe [--export imagem.bmp [preset 1-4]]\n";
            return 1;
        }
        AssignmentScene assignment;
        Framebuffer framebuffer(500, 500);
        Renderer renderer;
        int preset = (exporting && argc == 4) ? std::stoi(argv[3]) : 1;
        // Eye, At, Up point, distancia focal d, xmin, xmax, ymin, ymax
        Camera camera(Vector3(0, 0, 0), Vector3(0, 0, -200), Vector3(0, 1, 0),
                      30.0f, -35.0f, 35.0f, -35.0f, 35.0f);
        applyPreset(camera, preset);

        auto redraw = [&]()
        {
            renderer.render(framebuffer, assignment.scene, camera, assignment.light,
                            assignment.ambientLight, Color::fromRGB(100, 100, 100));
        };
        redraw();

        if (exporting)
        {
            framebuffer.saveBmp(argv[2]);
            std::cout << "Imagem salva: " << argv[2] << '\n';
            return 0;
        }
        std::cout << "Clique esquerdo: pick | Z/X: zoom in/out | 1-4: cameras | "
                     "P/O/B: perspectiva/ortografica/obliqua | ESC: sair\n";
        Display::Callbacks callbacks;
        callbacks.onClick = [&](int col, int row)
        {
            HitRecord hit;
            if (renderer.pick(assignment.scene, camera, col, row,
                              framebuffer.width(), framebuffer.height(), hit))
                std::cout << "Pick (" << col << ", " << row << "): "
                          << assignment.scene.nameOf(hit.objectId) << '\n';
            else
                std::cout << "Pick (" << col << ", " << row << "): fundo\n";
        };
        callbacks.onKey = [&](int key)
        {
            switch (key)
            {
            case GLFW_KEY_Z: camera.zoom(1.25f); break;       // zoom in
            case GLFW_KEY_X: camera.zoom(0.80f); break;       // zoom out
            case GLFW_KEY_1: case GLFW_KEY_2: case GLFW_KEY_3: case GLFW_KEY_4:
                preset = key - GLFW_KEY_0;
                applyPreset(camera, preset);
                break;
            case GLFW_KEY_P: applyPreset(camera, preset); break;
            case GLFW_KEY_O:
                camera.setProjection(Projection::Orthographic);
                camera.setWindow(-150.0f, 150.0f, -150.0f, 150.0f);  // janela em unidades do mundo
                break;
            case GLFW_KEY_B:
                camera.setProjection(Projection::Oblique);
                camera.setObliqueShear(0.4f, 0.2f);
                camera.setWindow(-150.0f, 150.0f, -150.0f, 150.0f);
                break;
            default: return;
            }
            redraw();
        };
        Display::show(framebuffer, "Tarefa 5 - Cena com textura e cubo", callbacks);
    }
    catch (const std::exception& error)
    {
        std::cerr << "ERRO: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
