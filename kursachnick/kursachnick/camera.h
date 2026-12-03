#pragma once

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Shader.h"



using namespace std;
class Camera
{
public:
    Camera(GLFWwindow* window, Shader& shader);

    glm::vec3& getPosition();
    glm::vec3& getAngle();
    glm::vec3& getUpVector();

    void init(Shader& shader);


    void pose(glm::vec3& position, glm::vec3& angle);

    void move(const glm::vec3& amount);
    void rotate(const glm::vec3& amount);
    glm::vec3 getAABBmin() const;
    glm::vec3 getAABBmax() const;
    void update();
    float           FOV = 90.f;
    void            setBounds(const glm::vec3& min, const glm::vec3& max);
    glm::mat4       projection;
private:
    GLFWwindow* window;

    glm::vec3       position;
    glm::vec3       boundsMin = glm::vec3(-9.0f, 0.0f, -9.0f);
    glm::vec3       boundsMax = glm::vec3(9.0f, 0.0f, 9.0f);
    glm::vec3       angle;
    
    glm::mat4       view;

    glm::vec3       lookAt;
    glm::vec3       upVector;

    GLuint          uPosition;
    GLuint          uProjection;
    GLuint          uView;
};
