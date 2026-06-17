#pragma once

#include <vector>

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "Input.h"

using namespace std;
class Drawer
{
public:
    Drawer(GLFWwindow* window);

    void render(std::vector<baseClass*>& bodies);

private:
    GLFWwindow* window;

    GLuint      points_vbo;
    GLuint      normals_vbo;
    GLuint      tex_vbo;
    GLuint      vao;
};
