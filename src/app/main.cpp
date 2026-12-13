#include <chrono>
#include "imgui.h"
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
    case 1:  // visao geral pelo lado maior (a rede aparece de perfil)
        camera.setLookAt(Vector3(187, 150, 330), Vector3(187, 80, 126), Vector3(187, 151, 330));
        break;
    case 2:  // diagonal: rede e raquete visiveis
        camera.setLookAt(Vector3(390, 140, 320), Vector3(187, 80, 126), Vector3(390, 141, 320));
        break;
    case 3:  // proximo da bola e da sombra
        camera.setLookAt(Vector3(265, 92, 150), Vector3(247, 83, 126), Vector3(265, 93, 150));
        break;
    case 4:  // pela cabeceira: a rede aparece de frente
        camera.setLookAt(Vector3(420, 110, 126), Vector3(187, 80, 126), Vector3(420, 111, 126));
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
            std::cerr << "Uso: TrabalhoFinal.exe [--export imagem.bmp [preset 1-4]]\n";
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

        double renderMs = 0.0;  // tempo do ultimo render, mostrado no painel
        auto redraw = [&]()
        {
            const auto inicio = std::chrono::steady_clock::now();
            renderer.render(framebuffer, assignment.scene, camera, assignment.light,
                            assignment.ambientLight, Color::fromRGB(100, 100, 100));
            renderMs = std::chrono::duration<double, std::milli>(
                std::chrono::steady_clock::now() - inicio).count();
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
        std::string pickResult = "(clique na imagem)";
        callbacks.onClick = [&](int col, int row)
        {
            HitRecord hit;
            const bool achou = renderer.pick(assignment.scene, camera, col, row,
                                             framebuffer.width(), framebuffer.height(), hit);
            const std::string nome = achou ? assignment.scene.nameOf(hit.objectId) : "fundo";
            pickResult = nome + "  (pixel " + std::to_string(col) + ", " + std::to_string(row) + ")";
            std::cout << "Pick (" << col << ", " << row << "): " << nome << '\n';
        };
        callbacks.onKey = [&](int key)
        {
            switch (key)
            {
            case GLFW_KEY_Z: camera.setFocalDistance(camera.focalDistance() * 1.25f); break;  // zoom in
            case GLFW_KEY_X: camera.setFocalDistance(camera.focalDistance() * 0.80f); break;  // zoom out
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

        std::string erroCamera;     // mensagem se a camera digitada for invalida
        std::string mensagemSalvar;
        callbacks.onGui = [&]()
        {
            auto rotulo = [](const char* texto)
            {
                ImGui::AlignTextToFramePadding();
                ImGui::TextUnformatted(texto);
                ImGui::SameLine(150);          // coluna onde comecam os campos
                ImGui::SetNextItemWidth(-1);   // campo ocupa o restante da largura
            };
            // ---------- PICK ----------
            ImGui::SeparatorText("Pick (clique na imagem)");
            ImGui::TextWrapped("Ultimo: %s", pickResult.c_str());

            // ---------- CAMERA ----------
            ImGui::SeparatorText("Camera");
            // Os valores sao lidos da camera a cada quadro (teclas e painel ficam sincronizados).
            float eye[3] = {camera.eye().x, camera.eye().y, camera.eye().z};
            float at[3] = {camera.at().x, camera.at().y, camera.at().z};
            float up[3] = {camera.upPoint().x, camera.upPoint().y, camera.upPoint().z};
            float d = camera.focalDistance();
            float janela[4] = {camera.xmin(), camera.xmax(), camera.ymin(), camera.ymax()};

            bool lookAtMudou = false;
            rotulo("Eye");
            lookAtMudou |= ImGui::DragFloat3("##Eye", eye, 1.0f);
            rotulo("At");
            lookAtMudou |= ImGui::DragFloat3("##At", at, 1.0f);
            rotulo("Up point");
            lookAtMudou |= ImGui::DragFloat3("##Up", up, 1.0f);
            rotulo("d (dist. focal)");
            const bool dMudou = ImGui::SliderFloat("##d", &d, 5.0f, 200.0f);
            rotulo("Janela");
            const bool janelaMudou = ImGui::DragFloat4("##janela", janela, 0.5f);
            ImGui::TextDisabled("                          xmin         xmax         ymin         ymax");
            bool mudou = false;
            try
            {
                if (lookAtMudou) { camera.setLookAt(Vector3(eye[0], eye[1], eye[2]),
                                                    Vector3(at[0], at[1], at[2]),
                                                    Vector3(up[0], up[1], up[2])); mudou = true; }
                if (dMudou) { camera.setFocalDistance(d); mudou = true; }
                if (janelaMudou) { camera.setWindow(janela[0], janela[1], janela[2], janela[3]); mudou = true; }
                if (mudou) erroCamera.clear();
            }
            catch (const std::exception& e)
            {
                erroCamera = e.what();  // valor invalido: nao re-renderiza
                mudou = false;
            }
            if (!erroCamera.empty())
                ImGui::TextColored(ImVec4(1.0f, 0.4f, 0.4f, 1.0f), "%s", erroCamera.c_str());

            // zoom e presets
            if (ImGui::Button("Zoom -") && camera.getFocalDistance() * 0.80f>=5) { camera.setFocalDistance(camera.focalDistance() * 0.80f); mudou = true; }
            ImGui::SameLine();
            if (ImGui::Button("Zoom +") && camera.getFocalDistance() * 1.25f<=200) { camera.setFocalDistance(camera.focalDistance() * 1.25f); mudou = true; }
            for (int p = 1; p <= 4; ++p)
            {
                if (p > 1) ImGui::SameLine();
                const std::string rotulo = "Preset " + std::to_string(p);
                if (ImGui::Button(rotulo.c_str())) { preset = p; applyPreset(camera, preset); mudou = true; }
            }

            // projecao
            int proj = static_cast<int>(camera.projection());
            if (ImGui::RadioButton("Perspectiva", proj == 0)) { applyPreset(camera, preset); mudou = true; }
            ImGui::SameLine();
            if (ImGui::RadioButton("Ortografica", proj == 1))
            {
                camera.setProjection(Projection::Orthographic);
                camera.setWindow(-150.0f, 150.0f, -150.0f, 150.0f); mudou = true;
            }
            ImGui::SameLine();
            if (ImGui::RadioButton("Obliqua", proj == 2))
            {
                camera.setProjection(Projection::Oblique);
                camera.setObliqueShear(0.4f, 0.2f);
                camera.setWindow(-150.0f, 150.0f, -150.0f, 150.0f); mudou = true;
            }

            ImGui::SeparatorText("Transformações");
            using RacketAxis = AssignmentScene::RacketAxis;
            using BallSide = AssignmentScene::BallSide;

            // lê os valores da cena para que o painel mostre o estado atual.
            float angle = assignment.racketAngle();
            RacketAxis axis = assignment.racketAxis();
            rotulo("Inclinação da raquete");
            bool racketChanged = ImGui::SliderFloat("##racketAngle", &angle, -60.0f, 60.0f,
                                                    "%.1f graus", ImGuiSliderFlags_AlwaysClamp);
            rotulo("Eixo da raquete");
            if (ImGui::RadioButton("Eixo Z", axis == RacketAxis::Z))
            {
                axis = RacketAxis::Z;
                racketChanged = true;
            }
            ImGui::SameLine();
            if (ImGui::RadioButton("Eixo inclinado", axis == RacketAxis::Inclined))
            {
                axis = RacketAxis::Inclined;
                racketChanged = true;
            }
            if (racketChanged)
            {
                assignment.setRacketRotation(angle, axis);
                mudou = true;
            }

            float yaw = assignment.racketYaw();
            rotulo("Giro em Y");
            if (ImGui::SliderFloat("##racketYaw", &yaw, -180.0f, 180.0f,
                                   "%.1f graus", ImGuiSliderFlags_AlwaysClamp))
            {
                assignment.setRacketYaw(yaw);
                mudou = true;
            }

            BallSide side = assignment.ballSide();
            rotulo("Lado da bola");
            bool ballChanged = false;
            if (ImGui::RadioButton("Esquerda", side == BallSide::Left))
            {
                side = BallSide::Left;
                ballChanged = true;
            }
            ImGui::SameLine();
            if (ImGui::RadioButton("Direita", side == BallSide::Right))
            {
                side = BallSide::Right;
                ballChanged = true;
            }
            float radius = assignment.ballRadius();
            rotulo("Raio da bola");
            ballChanged |= ImGui::SliderFloat("##ballRadius", &radius,
                                              AssignmentScene::minBallRadius, AssignmentScene::maxBallRadius,
                                              "%.1f cm", ImGuiSliderFlags_AlwaysClamp);
            if (ballChanged)
            {
                assignment.setBall(side, radius);
                mudou = true;
            }

            // luzes
            ImGui::SeparatorText("Luzes");
            float luz[3] = {assignment.light.position.x, assignment.light.position.y,
                            assignment.light.position.z};
            rotulo("Luz pontual");
            if (ImGui::DragFloat3("##Luz pontual (x y z)", luz, 1.0f))
            {
                assignment.light.position = Vector3(luz[0], luz[1], luz[2]);
                mudou = true;
            }
            float intensidade = assignment.light.intensity.r;
            rotulo("Intensidade da luz");
            if (ImGui::SliderFloat("##Intensidade da luz", &intensidade, 0.0f, 1.0f))
            {
                assignment.light.intensity = Color(intensidade, intensidade, intensidade);
                mudou = true;
            }
            float ambiente = assignment.ambientLight.r;
            rotulo("Luz ambiente");
            if (ImGui::SliderFloat("##Luz ambiente", &ambiente, 0.0f, 1.0f))
            {
                assignment.ambientLight = Color(ambiente, ambiente, ambiente);
                mudou = true;
            }

            // ---------- IMAGEM ----------
            ImGui::SeparatorText("Imagem");
            if (ImGui::Button("Salvar BMP (cena.bmp)"))
            {
                framebuffer.saveBmp("cena.bmp");
                mensagemSalvar = "Salvo em cena.bmp (pasta onde o programa roda)";
            }
            if (!mensagemSalvar.empty()) ImGui::TextWrapped("%s", mensagemSalvar.c_str());
            ImGui::Text("Ultimo render: %.0f ms", renderMs);

            if (mudou) redraw();
        };

        Display::show(framebuffer, "TrabalhoFinal", callbacks);
    }
    catch (const std::exception& error)
    {
        std::cerr << "ERRO: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
