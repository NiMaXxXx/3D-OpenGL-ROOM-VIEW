#pragma once

#include <iostream>

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include "camera.h"
#include "object.h"

using namespace std;
class Input
{
public:
    Input(GLFWwindow* window, Camera& camera);

    void update(std::vector<baseClass*>& bodies, glm::vec3 deckcoord);


private:
    const float SENSITIVITY = 0.2F;
    const float MOVEMENT_SPEED = 0.085F;

    GLFWwindow* window;

    Camera& camera;

    glm::vec2 mousePosition;

    static void cursorPosCallback(GLFWwindow* window, double xpos, double ypos);
    void mouseCallback(double xpos, double ypos);
};