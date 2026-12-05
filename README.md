# Trabalho final de Computação Gráfica — tênis de mesa

**Apresentação em 14/12/2026.** O objetivo é construir uma cena de tênis de mesa com raquete, rede e bola, gerada por ray casting. Esta cópia começa com a cena da Tarefa 5. O grupo priorizou os requisitos obrigatórios. Os três integrantes devem conseguir editar a cena durante a arguição.

## Compilar, testar e exportar

Abra **a pasta deste README** no VS Code. As configurações usam o compilador C++17, CMake, Ninja e GDB do MSYS2 UCRT64 em `C:\msys64\ucrt64\bin`. Use **Ctrl+Shift+B** para compilar e **F5** para abrir a janela. O executável conserva o nome `Tarefa5.exe`. Pressione Esc para sair.

No PowerShell, a partir desta pasta:

```powershell
$env:Path = "C:\msys64\ucrt64\bin;$env:Path"
cmake -S . -B build-vscode -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_COMPILER=C:/msys64/ucrt64/bin/g++.exe -DCMAKE_MAKE_PROGRAM=C:/msys64/ucrt64/bin/ninja.exe
cmake --build build-vscode
ctest --test-dir build-vscode --output-on-failure
.\build-vscode\Tarefa5.exe --export .\build-vscode\cena.bmp
```

Na primeira configuração, o CMake busca o GLFW 3.4. Para compilar sem download nesta máquina, acrescente `"-DFETCHCONTENT_SOURCE_DIR_GLFW:PATH=$((Resolve-Path '../Tarefa 5/build-vscode/_deps/glfw-src').Path)"` ao comando de configuração. O BMP exportado tem 500 × 500 pixels. Os testes herdados verificam a base da Tarefa 5.

## Estrutura do projeto

A pasta `src` guarda as implementações, e `include` guarda os cabeçalhos com a mesma divisão por assunto.

- `app` reúne o ponto de entrada `main.cpp` e a janela GLFW.
- `cena` reúne a montagem da cena, as posições iniciais e a busca pelos objetos atingidos.
- `geometria` reúne as formas, suas interseções e o registro de acerto.
- `matematica` reúne vetores e raios.
- `renderizacao` reúne o renderizador, a imagem, os materiais, as luzes e a textura.
- `include/transformacoes` guarda o giro reutilizável em [RotatedObject.h](include/transformacoes/RotatedObject.h).
- `tests` guarda os testes, e `referencias/camera` guarda o código de referência da câmera.

## Requisitos obrigatórios

### 1.1–1.2 Tema e primeiro octante

- **Base existente:** Cena de exemplo com planos infinitos e coordenadas negativas
- **Entrega:** Montar a mesa e suas peças. Usar piso finito, caso haja piso, e conferir que toda a geometria transformada tem x, y e z estritamente positivos.
- **Responsável:** Caio, com Carlos nas transformações

### 1.3.1 Esfera, cilindro, cone e malha

- **Base existente:** Interseção com as três primitivas e um cubo analítico
- **Entrega:** Usar esfera para a bola, incorporar cilindro e cone ao tema e implementar uma malha. O tampo pode usar oito vértices e doze triângulos.
- **Responsável:** Caio

### 1.3.2–1.3.3 Materiais e textura

- **Base existente:** Coeficientes ambiente, difuso e especular, expoente de brilho e madeira procedural aplicada ao piso
- **Entrega:** Distinguir pelo menos quatro materiais e aplicar uma textura visível. Exemplos possíveis são borracha, metal, plástico e madeira.
- **Responsável:** Carlos

### 1.4.1–1.4.3 Transformações

- **Base existente:** O cubo usa escala uniforme e translação
- **Entrega:** Demonstrar translação, escala, rotação em X, Y ou Z e rotação em eixo arbitrário por um dos métodos aceitos.
- **Responsável:** Carlos

### 1.5 e 4 Luzes e sombra

- **Base existente:** Fonte pontual, iluminação ambiente e raio de sombra até a fonte
- **Entrega:** Reposicionar a fonte e ajustar as intensidades para que a sombra da bola seja visível sobre o tampo.
- **Responsável:** Carlos

### 2 e 3.1 Câmera e perspectiva

- **Base existente:** Perspectiva com olho e janela fixos. Há uma câmera orientável de referência.
- **Entrega:** Especificar Eye, At, Up point, distância focal e os limites xmin, xmax, ymin, ymax. Mostrar zoom in e zoom out alterando os parâmetros da câmera.
- **Responsável:** Bianca

### 5.1 Pick

- **Base existente:** Janela GLFW e busca da interseção mais próxima
- **Entrega:** Converter clique em pixel, gerar o raio da câmera e identificar a peça visível, inclusive quando várias peças se sobrepõem. Tratar clique no fundo.
- **Responsável:** Bianca, com Caio na identificação

### 6 Imagem

- **Base existente:** Renderização por raio por pixel e exportação BMP em 500 × 500
- **Entrega:** Exportar e conferir a imagem da cena final.
- **Responsável:** Os três


## Frentes e dependências

**Bianca — Câmera e Interação.** Comece com a cena existente. Em [Renderer.cpp](src/renderizacao/Renderer.cpp), localize a geração do raio de cada pixel. A [câmera de referência](referencias/camera/Camera.cpp) usa Eye, At, direção vertical e abertura angular. Ao integrá-la, adapte o produto vetorial usado na base da câmera à classe de vetores do projeto e converta o Up point do enunciado em direção com `UpPoint - Eye`. Explicite a distância focal e os quatro limites da janela. Em [Display.cpp](src/app/Display.cpp), conecte a entrada do mouse à mesma geração de raios usada para desenhar. **Depende de Caio** para combinar os nomes das peças e, ao final, ajustar o enquadramento às dimensões da mesa.

**Caio — Cena e Geometria.** Comece em [AssignmentScene.cpp](src/cena/AssignmentScene.cpp). Defina a unidade da cena, as dimensões do tampo e as posições das peças. Implemente a interseção raio–triângulo da malha para que ela participe do desenho, das sombras e do pick. Combine com Bianca como o objeto atingido em [Scene.cpp](src/cena/Scene.cpp) será associado ao nome da peça. **Depende de Carlos** para combinar a origem local, o pivô e a ordem de transformação da raquete. Confira o primeiro octante depois de aplicar as transformações, incluindo a extensão de peças curvas.

**Carlos — Transformações e Aparência.** Comece com a conversão local–mundo de [Cube.cpp](src/geometria/Cube.cpp). Planeje como mover, escalar e girar as peças sem perder a correspondência entre geometria, normais e interseções. Os materiais atuais são atribuídos na montagem da cena. A fonte e a intensidade ambiente ficam em [AssignmentScene.h](include/cena/AssignmentScene.h), e o cálculo de luz e sombra fica em [Renderer.cpp](src/renderizacao/Renderer.cpp). **Depende de Caio** para aplicar o giro ao conjunto cabeça–cabo e ajustar a sombra com as posições finais da bola e do tampo. Os testes iniciais de transformação e iluminação podem usar a cena herdada.

**Decisões abertas do grupo.** Escolher entre mudança de sistema de coordenadas e quatérnios para a rotação arbitrária. Definir a função do cone na composição, por exemplo, como marcador de treino. Os itens de bônus ficam para depois dos obrigatórios.

## Guia de arguição para os três

Cada integrante deve conseguir localizar o parâmetro, prever o efeito, editar, recompilar e mostrar a mudança.

### “Mostre a mesa de lado.”

- **Onde editar:** Hoje o olho e a direção dos raios ficam no renderizador. Com a câmera integrada, desloque Eye para a lateral e mantenha At na peça de interesse.
- **Resultado esperado:** O ângulo muda e a peça continua enquadrada. Para demonstrar apenas zoom, mantenha Eye e At e altere a abertura da janela.

### “Coloque a bola na outra metade.”

- **Onde editar:** Na montagem da cena, edite o centro da esfera. Com Y vertical, use a altura do topo do tampo mais o raio para apoiá-la.
- **Resultado esperado:** A bola atravessa a linha da rede e toca o tampo sem afundar. Hoje já é possível praticar deslocando a esfera de exemplo.

### “Gire a raquete pelo cabo.”

- **Onde editar:** Quando a raquete e as rotações estiverem integradas, altere o ângulo da transformação comum à cabeça e ao cabo, mantendo o pivô acordado.
- **Resultado esperado:** A cabeça descreve um arco, o pivô fica parado e as peças continuam unidas.

### “Mude a sombra de lugar.”

- **Onde editar:** Altere a posição de `light` em [AssignmentScene.h](include/cena/AssignmentScene.h). A cena atual já permite esse ensaio.
- **Resultado esperado:** A sombra se desloca ao mudar a posição da fonte. Alterar apenas a intensidade ambiente modifica a claridade da sombra.

# trabalhofinal-cg
