#include"Camera.h"

void Camera::SetViewMat(Shader* shader, int width, int height){
	glm::mat4 view = glm::lookAt(camPos, camPos+camFront, camUp);
	shader->setMat4("view", view);
	glm::mat4 projection = glm::perspective(glm::radians(fov), (float)width / (float)height, 0.1f, 10000.0f);
	shader->setMat4("projection", projection);
}
void Camera::processInp(GLFWwindow* win,float dt){
	const float camSpd = 50.0f*dt;
	
	if (glfwGetKey(win, GLFW_KEY_W) == GLFW_PRESS)
		camPos += camSpd * camFront;
	if (glfwGetKey(win, GLFW_KEY_S) == GLFW_PRESS)
		camPos -= camSpd * camFront;
	if (glfwGetKey(win, GLFW_KEY_A) == GLFW_PRESS)
		camPos -= glm::normalize(glm::cross(camFront, camUp)) * camSpd;
	if (glfwGetKey(win, GLFW_KEY_D) == GLFW_PRESS)
		camPos += glm::normalize(glm::cross(camFront, camUp)) * camSpd;

    if (glfwGetKey(win, GLFW_KEY_L) == GLFW_PRESS)
        isL = true;
    if (glfwGetKey(win, GLFW_KEY_K) == GLFW_PRESS)
        isL = false;
    
    if(isL)
        glfwSetInputMode(win, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    if(!isL)
        glfwSetInputMode(win, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
}
void Camera::mouse_callback(GLFWwindow* window, double xpos, double ypos)
{

    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }
  
    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; 
    lastX = xpos;
    lastY = ypos;

    float sensitivity = 0.1f;
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw   += xoffset;
    pitch += yoffset;

    if(pitch > 89.0f)
        pitch = 89.0f;
    if(pitch < -89.0f)
        pitch = -89.0f;

    glm::vec3 direction;
    direction.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    direction.y = sin(glm::radians(pitch));
    direction.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    camFront = glm::normalize(direction);
    glm::vec3 worldUp = glm::vec3(0.0f, 1.0f, 0.0f);
    camRght = glm::normalize(glm::cross(camFront, worldUp));
    camUp   = glm::normalize(glm::cross(camRght, camFront));
}

glm::mat4 Camera::GetViewMatrix() {
	return glm::lookAt(camPos, camPos + camFront, camUp);
}
