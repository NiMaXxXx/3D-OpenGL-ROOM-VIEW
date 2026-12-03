#include "Input.h"

Input::Input(GLFWwindow* window, Camera& camera)
    : window(window), camera(camera), mousePosition(glm::vec2(0.0f, 0.0f))
{
    lastTime = glfwGetTime();
    glfwSetWindowUserPointer(window, this);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetCursorPosCallback(window, cursorPosCallback);

}

void Input::update(std::vector<baseClass*>& bodies)
{
    double now = glfwGetTime();
    float deltatime = static_cast<float>(now - lastTime);
    lastTime = now;

    // clamp delta time to avoid jumps after a pause or window drag
    if (deltatime < 0.0f) deltatime = 0.0f;
    if (deltatime > 0.1f) deltatime = 0.1f;
    static bool RIGHTclick = false;
    speed = MOVEMENT_SPEED * deltatime;

    // Forward vector for movement (flattened to XZ plane -- no vertical component).
    float yaw = camera.getAngle().y;
    glm::vec3 front = glm::normalize(glm::vec3(
        sin(glm::radians(yaw)),
        0.0f,
        cos(glm::radians(yaw))
    ));

    glm::vec3 right = glm::normalize(glm::cross(front, camera.getUpVector()));

    glm::vec3 movement(0.0f);

    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) { glfwSetWindowShouldClose(window, true); }


    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_2) == GLFW_PRESS) {
        RIGHTclick = true;
        if (RIGHTclick) {
            camera.FOV -= ZOOM_speed * deltatime;
            if (camera.FOV < 40.f) camera.FOV = 40.f;
        }
    }
    else if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_2) == GLFW_RELEASE) {
        RIGHTclick = false;
        if (!RIGHTclick) {
            camera.FOV += ZOOM_speed * deltatime;
            if (camera.FOV > 90.f) camera.FOV = 90.f;
        }
    }

    int width, height;
    glfwGetWindowSize(window, &width, &height);
    camera.projection = glm::perspective(
        glm::radians(camera.FOV),
        (float)width / (float)height,
        0.01f, 300.0f
    );





    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) { movement += front; }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) { movement -= front; }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) { movement -= right; }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) { movement += right; }

    if (glm::length(movement) > 0.0f) {
        movement = glm::normalize(movement) * speed;

        // позиция в итоге не должна выходить за границы комнаты
        glm::vec3 newPosition = camera.getPosition();

        // X-ось
        glm::vec3 tempPosX = newPosition;
        tempPosX.x += movement.x;
        if (!checkAABBCollision(tempPosX, bodies)) {
            newPosition.x = tempPosX.x;
        }

        // Z-ось
        glm::vec3 tempPosZ = newPosition;
        tempPosZ.z += movement.z;
        if (!checkAABBCollision(tempPosZ, bodies)) {
            newPosition.z = tempPosZ.z;
        }

        // Y не меняется (камерa фиксирована на уровне глаз)
        camera.move(newPosition - camera.getPosition());
    }
}





bool Input::checkAABBCollision(const glm::vec3& pos, std::vector<baseClass*>& bodies) {
    // AABB для камеры на основе её позиции
    glm::vec3 camMin = pos - glm::vec3(0.3f, 0.5f, 0.3f);
    glm::vec3 camMax = pos + glm::vec3(0.3f, 0.5f, 0.3f);

    for (auto& obj : bodies) {
        glm::vec3 objMin = obj->getAABBmin();
        glm::vec3 objMax = obj->getAABBmax();

        // Плоскость (X/Z) collision: высота камеры фиксирована и не блокирует движение
        if (camMax.x > objMin.x && camMin.x < objMax.x &&
            camMax.z > objMin.z && camMin.z < objMax.z)
        {
            return true;
        }
    }
    return false;
}

void Input::mouseCallback(double xpos, double ypos)
{
    if (mousePosition == glm::vec2(0.0f, 0.0f)) { mousePosition = glm::vec2(xpos, ypos); }

    glm::vec2 offset = mousePosition - glm::vec2(xpos, ypos);
    mousePosition = glm::vec2(xpos, ypos);

    camera.rotate(glm::vec3(offset.y * SENSITIVITY, offset.x * SENSITIVITY, 0.0f));
}

void Input::cursorPosCallback(GLFWwindow* window, double xpos, double ypos)
{
    Input* input = static_cast<Input*>(glfwGetWindowUserPointer(window));
    if (input)
    {
        input->mouseCallback(xpos, ypos);
    }
}