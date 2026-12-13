cmake_minimum_required(VERSION 3.21)

project(Tarefa5 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.4
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(glfw)

# --- Dear ImGui (interface grafica) ---
FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.91.9
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(imgui)

add_library(imgui STATIC
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl2.cpp
)
target_include_directories(imgui PUBLIC ${imgui_SOURCE_DIR} ${imgui_SOURCE_DIR}/backends)
target_link_libraries(imgui PUBLIC glfw)

add_library(tarefa5_core
    src/cena/AssignmentScene.cpp
    src/cena/Scene.cpp
    src/geometria/Cone.cpp
    src/geometria/Cube.cpp
    src/geometria/Mesh.cpp
    src/geometria/Cylinder.cpp
    src/geometria/Plane.cpp
    src/geometria/Sphere.cpp
    src/camera/Camera.cpp
    src/matematica/Ray.cpp
    src/matematica/Vector3.cpp
    src/renderizacao/Color.cpp
    src/renderizacao/Framebuffer.cpp
    src/renderizacao/Renderer.cpp
    src/renderizacao/WoodTexture.cpp
)
target_include_directories(tarefa5_core PUBLIC include)

add_executable(Tarefa5 src/app/Display.cpp src/app/main.cpp)
target_link_libraries(Tarefa5 PRIVATE tarefa5_core glfw imgui)

if(WIN32)
    target_link_libraries(Tarefa5 PRIVATE opengl32)
else()
    find_package(OpenGL REQUIRED)
    target_link_libraries(Tarefa5 PRIVATE OpenGL::GL)
endif()

add_executable(Tarefa5Tests tests/testes.cpp)
target_link_libraries(Tarefa5Tests PRIVATE tarefa5_core)

if(MINGW)
    target_link_options(Tarefa5 PRIVATE -static -static-libgcc -static-libstdc++)
    target_link_options(Tarefa5Tests PRIVATE -static -static-libgcc -static-libstdc++)
endif()

if(MSVC)
    target_compile_options(tarefa5_core PRIVATE /W4 /permissive- /utf-8)
    target_compile_options(Tarefa5 PRIVATE /W4 /permissive- /utf-8)
    target_compile_options(Tarefa5Tests PRIVATE /W4 /permissive- /utf-8)
else()
    target_compile_options(tarefa5_core PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(Tarefa5 PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(Tarefa5Tests PRIVATE -Wall -Wextra -Wpedantic)
endif()

enable_testing()
add_test(NAME testes_tarefa5 COMMAND Tarefa5Tests)
