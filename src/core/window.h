#pragma once

#include<glad/glad.h>
#include<GLFW/glfw3.h>

inline int winW = 1920;
inline int winH = 1080;

float dt = 0.0f;
float lF = 0.0f;

void hintWin(){
	glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GL_TRUE);
	glfwWindowHint(GLFW_SAMPLES, 4);
}
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);
	winW = width;
	winH = height;
}
void createWindow(GLFWwindow* window){
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
	glfwMakeContextCurrent(window);
	gladLoadGL();
	glViewport(0, 0, winW, winH);

	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LESS);
	glEnable(GL_STENCIL_TEST);
	glEnable(GL_BLEND);
	glEnable(GL_MULTISAMPLE);
	glEnable(GL_CULL_FACE);
}
void updateWin(){
	glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}
void swapBuffer(GLFWwindow* window){
	glfwSwapBuffers(window);
	glfwPollEvents();    
}
void calcDT(){
	float currFrame = glfwGetTime();
	dt = currFrame-lF;
	lF=currFrame;
}

