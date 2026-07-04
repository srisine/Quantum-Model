#ifndef CAMERA_H
#define CAMERA_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include<glad/glad.h>
#include<GLFW/glfw3.h>

#include"ShaderClass.h"

class Camera{
	public:

        bool isL = true;

		glm::vec3 camPos = glm::vec3(0.0f);
		glm::vec3 camFront = glm::vec3(0.0f, 0.0f, -1.0f);

		glm::vec3 camTarget = glm::vec3(0.0f);
		glm::vec3 camDir = glm::normalize(camPos-camTarget);

		glm::vec3 camUp = glm::vec3(0.0f, 1.0f, 0.0f);
		glm::vec3 camRght = glm::normalize(glm::cross(camUp, camDir));
		
		bool firstMouse = true;
		float yaw = -90.0f;	
		float pitch = 0.0f;
		float lastX = 800.0f / 2.0;
		float lastY = 600.0 / 2.0;
		float fov = 45.0f;

		void SetViewMat(Shader* shader, int width, int height);
		void processInp(GLFWwindow* win,float dt);
		void mouse_callback(GLFWwindow* window, double xpos, double ypos);
        glm::mat4 GetViewMatrix();
};

#endif
