#pragma once

#include <iostream>

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include "camera.h"
#include "sofa.h"
#include "lamp.h"
#include "Comod.h"
#include "Room.h"
#include "Picture.h"
#include "TV.h"

using namespace std;
class Input
{
public:
    Input(GLFWwindow* window, Camera& camera);

    void update(std::vector<baseClass*>& bodies);


private:
    const float SENSITIVITY = 0.15F;
    const float MOVEMENT_SPEED = 4.9F;
    const float ZOOM_speed = 100.f;
    float speed;
    double lastTime = 0.0;
    bool checkAABBCollision(const glm::vec3& pos, std::vector<baseClass*>& bodies);

    GLFWwindow* window;

    Camera& camera;

    glm::vec2 mousePosition;

    static void cursorPosCallback(GLFWwindow* window, double xpos, double ypos);
    void mouseCallback(double xpos, double ypos);
};