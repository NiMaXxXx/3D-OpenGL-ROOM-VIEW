#include "Camera.h"

Camera::Camera(GLFWwindow* window, Shader& shader)
{
    position = glm::vec3(0.0f, 3.0f, 3.0f);
    angle = glm::vec3(0.0f, 180.0f, 0.0f);

    int width, height;
    glfwGetWindowSize(window, &width, &height);

    projection = glm::perspective
    (
        glm::radians(FOV),
        (float)width / (float)height,
        0.01f, 300.0f
    );

    upVector = glm::vec3(0.0f, 1.0f, 0.0f);

    lookAt = position + glm::vec3
    (
        cos(glm::radians(angle.x)) * sin(glm::radians(angle.y)),
        sin(glm::radians(angle.x)),
        cos(glm::radians(angle.x)) * cos(glm::radians(angle.y))
    );

    view = glm::lookAt(position, lookAt, upVector);

    uPosition = glGetUniformLocation(shader.getProgram(), "cam_pos");
    uProjection = glGetUniformLocation(shader.getProgram(), "projection");
    uView = glGetUniformLocation(shader.getProgram(), "view");

    glUniform3f(uPosition, position.x, position.y, position.z);
    glUniformMatrix4fv(uProjection, 1, GL_FALSE, &projection[0][0]);
    glUniformMatrix4fv(uView, 1, GL_FALSE, &view[0][0]);
}

glm::vec3& Camera::getPosition() { return position; }
glm::vec3& Camera::getAngle() { return angle; }
glm::vec3& Camera::getUpVector() { return upVector; }

// Rotation limits for camera pitch to avoid going upside down
glm::vec3 Camera::getAABBmin() const{
    return position - glm::vec3(0.3f, 0.5f, 0.3f);
}

glm::vec3 Camera::getAABBmax() const{
    return position + glm::vec3(0.3f, 0.5f, 0.3f);
}

void Camera::pose(glm::vec3& position, glm::vec3& angle)
{
    this->position = position;
    this->angle = angle;
}

void Camera::move(const glm::vec3& amount)
{
    // Y is locked to eye level (the camera does not walk vertically here).
    float minY = 3.0f;
    float maxY = 3.05f;
    float newY = position.y + amount.y;
    if (newY < minY) newY = minY;
    if (newY > maxY) newY = maxY;
    position.y = newY;

    // X and Z movement are clamped to the walkable area bounds.
    float minX = boundsMin.x + 0.3f;
    float maxX = boundsMax.x - 0.3f;
    float minZ = boundsMin.z + 0.3f;
    float maxZ = boundsMax.z - 0.3f;

    float newX = position.x + amount.x;
    if (newX < minX) newX = minX;
    if (newX > maxX) newX = maxX;
    position.x = newX;

    float newZ = position.z + amount.z;
    if (newZ < minZ) newZ = minZ;
    if (newZ > maxZ) newZ = maxZ;
    position.z = newZ;
}

void Camera::rotate(const glm::vec3& amount)
{
    // Pitch (X) - vertical rotation - limited to reasonable range to avoid flipping
    float newx = angle.x + amount.x;
    float minx = -89.f;  // Looking up to near vertical (but not fully up)
    float maxx = 89.f;   // Looking down to near vertical (but not fully down)

    if (newx < minx) newx = minx;
    if (newx > maxx) newx = maxx;

    angle.x = newx;
    angle.y += amount.y;  // Yaw (horizontal rotation) - no limits needed
    angle.z += amount.z;  // Roll - no limits needed
}

void Camera::update()
{
    lookAt = position + glm::vec3
    (
        cos(glm::radians(angle.x)) * sin(glm::radians(angle.y)),
        sin(glm::radians(angle.x)),
        cos(glm::radians(angle.x)) * cos(glm::radians(angle.y))
    );

    view = glm::lookAt(position, lookAt, upVector);

    glUniform3f(uPosition, position.x, position.y, position.z);
    glUniformMatrix4fv(uProjection, 1, GL_FALSE, &projection[0][0]);
    glUniformMatrix4fv(uView, 1, GL_FALSE, &view[0][0]);
}

void Camera::setBounds(const glm::vec3& min, const glm::vec3& max)
{
    boundsMin = min;
    boundsMax = max;
}