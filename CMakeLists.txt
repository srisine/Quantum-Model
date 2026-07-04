cmake_minimum_required(VERSION 3.23)

project(engine VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    # -march=native ensures the compiler targets your laptop's exact hardware features.
    # -O3 turns on high-level optimizations safe for your specific architecture.
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -march=native -O3")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -march=native -O3")
endif()

add_executable(engine
    src/main.cpp
    src/glad.c

    src/renderer/ShaderClass.cpp
    src/renderer/Camera.cpp
    src/engine/GUI.cpp
    src/engine/genRndPos.cpp
    src/engine/nerdy.cpp
    src/renderer/saveBuf.cpp

    imgui/imgui.cpp
    imgui/imgui_draw.cpp
    imgui/imgui_tables.cpp
    imgui/imgui_widgets.cpp
    imgui/imgui_impl_glfw.cpp
    imgui/imgui_impl_opengl3.cpp
)

find_package(OpenGL REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)

target_link_libraries(engine PRIVATE
    glfw
    OpenGL::GL
    glm::glm
)

target_include_directories(engine PRIVATE
    src/core
    imgui
)
