#ifndef SAVEBUF_H
#define SAVEBUF_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <fstream>
#include <vector>
#include <iostream>

void saveScreenshot(const std::string& filename, int width, int height);

#endif
