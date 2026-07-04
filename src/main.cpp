#define GLM_ENABLE_EXPERIMENTAL 

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/string_cast.hpp>

#include <iostream>
#include <vector>
#include <string>

#include "core/window.h"
#include "renderer/ShaderClass.h"
#include "renderer/Camera.h"
#include "renderer/saveBuf.h"

#include "engine/GUI.h"
#include "engine/defs.h"
#include "engine/genRndPos.h"

int WIN_WIDTH = 1920;
int WIN_HEIGHT = 1080;

Camera cam;

int main() {
    hintWin();
    GLFWwindow* win = glfwCreateWindow(WIN_WIDTH, WIN_HEIGHT, "Quantum Point Render", NULL, NULL);
    createWindow(win);
    GUI gui(win);

    glEnable(GL_PROGRAM_POINT_SIZE);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    Shader quantumSdr("../Shaders/default.vs", "../Shaders/default.fg");

    int q_n = 3; 
    int q_l = 1; 
    int q_m = 0; 
    int totalParticles = 100000;    std::vector<Particle> electronCloud = generateQuantumOrbital(500000, 3, 2, 0);
    unsigned int VAO, VBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, electronCloud.size() * sizeof(Particle), electronCloud.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Particle), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, sizeof(Particle), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    while (!glfwWindowShouldClose(win)) {
        calcDT();
        WIN_WIDTH = winW;
        WIN_HEIGHT = winH;

        gui.createFrame();
        cam.processInp(win, dt);

        double xpos, ypos;
        glfwGetCursorPos(win, &xpos, &ypos);
        if (cam.isL) cam.mouse_callback(win, xpos, ypos);

        glViewport(0, 0, WIN_WIDTH, WIN_HEIGHT);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        quantumSdr.use();
        glm::mat4 projection = glm::perspective(glm::radians(45.0f), (float)WIN_WIDTH / WIN_HEIGHT, 0.1f, 100.0f);
        glm::mat4 view = cam.GetViewMatrix();
        glm::mat4 model = glm::mat4(1.0f);

        quantumSdr.setMat4("projection", projection);
        quantumSdr.setMat4("view", view);
        quantumSdr.setMat4("model", model);

        glBindVertexArray(VAO);
        glDrawArrays(GL_POINTS, 0, totalParticles); 
        glBindVertexArray(0);

        ImGui::Begin("Settings");
        ImGui::Text("FPS: %.1f", 1.0f / dt);
        ImGui::Separator();

        ImGui::Text("Quantum Shell Config");

        bool shouldRegenerate = false;

        if (ImGui::SliderInt("n (Shell)", &q_n, 1, 5)) {
            shouldRegenerate = true;
        }

        if (q_l >= q_n) { q_l = q_n - 1; shouldRegenerate = true; }

        if (ImGui::SliderInt("l (Subshell)", &q_l, 0, q_n - 1)) {
            shouldRegenerate = true;
        }

        if (q_m > q_l)  { q_m = q_l;  shouldRegenerate = true; }
        if (q_m < -q_l) { q_m = -q_l; shouldRegenerate = true; }

        if (ImGui::SliderInt("m (Orientation)", &q_m, -q_l, q_l)) {
            shouldRegenerate = true;
        }

        ImGui::Separator();

        const char* orbitalLabels[] = { "s", "p", "d", "f", "g" };
        ImGui::Text("Current Orbital: %d%s (m=%d)", q_n, orbitalLabels[q_l], q_m);

        if (shouldRegenerate) {
            electronCloud = generateQuantumOrbital(totalParticles, q_n, q_l, q_m);
            
            glBindBuffer(GL_ARRAY_BUFFER, VBO);
            glBufferData(GL_ARRAY_BUFFER, electronCloud.size() * sizeof(Particle), electronCloud.data(), GL_STATIC_DRAW);
        }

        ImGui::Separator();

        if (ImGui::Button("Render Image to Disk")) {
            std::string filename = "orbital_" + std::to_string(q_n) + "_" + std::to_string(q_l) + "_" + std::to_string(q_m) + ".bmp";
            saveScreenshot(filename, 1080, 1920);
        }

        ImGui::End();

        gui.renderFrame();

        swapBuffer(win);
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    
    glfwTerminate();
    gui.destroy();
    return 0;
}
