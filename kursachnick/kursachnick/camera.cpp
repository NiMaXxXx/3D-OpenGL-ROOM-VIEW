#include "Camera.h"


Camera::Camera(GLFWwindow* window, Shader& shader)
{
    position = glm::vec3(0.0f, 3.0f, 3.0f);
    angle = glm::vec3(-180.0f, 180.0f, 0.0f);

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

// Возвращает AABB камеры (можно настроить размер)
glm::vec3 Camera::getAABBmin() const{
    return position - glm::vec3(0.3f, 0.5f, 0.3f); // Размеры камеры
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
    // Ограничение по Y
    float newY = position.y + amount.y;
    float newX = position.x + amount.x;
    float newZ = position.z + amount.z;
    float minY = 3.0f; // Минимальная высота
    float maxY = 3.05f; // Максимальная высота
    float minX = -9.0f;
    float maxX = 9.0f;
    float minZ = -9.f;
    float maxZ = 9.f;
    if (newY < minY)
        newY = minY;
    if (newY > maxY)
        newY = maxY;

    // Применяем ограничение
    position.y = newY;

    // Остальные координаты (X и Z) изменяем без ограничений
    if (newX < minX) newX = minX;
    if (newX > maxX) newX = maxX;

    position.x = newX;


    if (newZ < minZ) newZ = minZ;
    if (newZ > maxZ) newZ = maxZ;

    position.z = newZ;


    position += amount;
    lookAt += amount;
}
void Camera::rotate(const glm::vec3& amount)
{
    float newx = angle.x + amount.x;
    float minx = -269.f;
    float maxx = -95.f;

    if (newx < minx) newx = minx;
    if (newx > maxx) newx = maxx;

    angle.x = newx;
    //cout << angle.x << endl;
    angle.y += amount.y;
    angle.z += amount.z;
    //angle += amount;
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
