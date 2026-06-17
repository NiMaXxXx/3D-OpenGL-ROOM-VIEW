#include "Input.h"

Input::Input(GLFWwindow* window, Camera& camera)
    : window(window), camera(camera), mousePosition(glm::vec2(0.0f, 0.0f))
{
    glfwSetWindowUserPointer(window, this);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetCursorPosCallback(window, cursorPosCallback);

}

void Input::update(std::vector<baseClass*>& bodies, glm::vec3 deckcoords)
{

    static int flag = 0;
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) { glfwSetWindowShouldClose(window, true); }
    float radius;
    glm::vec3 forward = glm::normalize(glm::vec3
    (
        cos(glm::radians(camera.getAngle().x)) * sin(glm::radians(camera.getAngle().y)),
        sin(glm::radians(camera.getAngle().x)),
        cos(glm::radians(camera.getAngle().x)) * cos(glm::radians(camera.getAngle().y))
    ));

    // Устанавливаем флаг, что клавиша была нажата
    static bool cardsVisible = false; // Флаг состояния видимости карт

    if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS)
    {
        
    }
    else if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_RELEASE)
    {
        
    }

    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS)
    {
        
    }

    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS)
    {
        
    }

    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS)
    {
        
    }

    if (glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS)
    {
        
    }

    if (glfwGetKey(window, GLFW_KEY_5) == GLFW_PRESS)
    {
        
    }

    if (glfwGetKey(window, GLFW_KEY_6) == GLFW_PRESS)
    {
        
    }

    if (glfwGetKey(window, GLFW_KEY_7) == GLFW_PRESS)
    {
        
    }

    if (glfwGetKey(window, GLFW_KEY_8) == GLFW_PRESS)
    {
        
    }

    if (glfwGetKey(window, GLFW_KEY_9) == GLFW_PRESS)
    {
       
    }

    if (glfwGetKey(window, GLFW_KEY_0) == GLFW_PRESS)
    {
        
    }

    if (glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS)
    {
        
    }


    // Определите флаг как переменную-член вашего класса или глобальную переменную
    bool isShiftDone = false;

    static int cardIndex = 0;  // Индекс текущей карты (пара: лицо и рубашка)

    static bool keyPressed = false;

    if (glfwGetKey(window, GLFW_KEY_I) == GLFW_PRESS && !keyPressed)  // Проверка на то, что клавиша нажата и не была нажата ранее
    {
        
    }
    else if (glfwGetKey(window, GLFW_KEY_I) == GLFW_RELEASE)
    {
        // Когда клавиша отпускается, сбрасываем флаг
        keyPressed = false;
    }

    glm::vec3 upVector = camera.getUpVector();
    glm::vec3 left = glm::normalize(glm::cross(upVector, forward));
    glm::vec3 right = glm::normalize(glm::cross(forward, upVector));
    glm::vec3 left_1 = glm::normalize(glm::cross(upVector, forward));
    glm::vec3 right_1 = glm::normalize(glm::cross(forward, upVector));

    glm::vec3 forward1 = glm::normalize(glm::vec3
    (
        cos(glm::radians(deckcoords.x)) * sin(glm::radians(deckcoords.y)),
        0.0f,
        cos(glm::radians(deckcoords.x)) * cos(glm::radians(deckcoords.y))
    ));


    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    {
        
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    {
        
    }

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    {
        
    }

    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    {
        
    }

    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) { camera.move(glm::vec3(0.0f, MOVEMENT_SPEED, 0.0f)); }
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) { camera.move(glm::vec3(0.0f, -MOVEMENT_SPEED, 0.0f)); }
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) { camera.move(forward * MOVEMENT_SPEED); }
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) { camera.move(-forward * MOVEMENT_SPEED); }
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) { camera.move(left * MOVEMENT_SPEED); }
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) { camera.move(right * MOVEMENT_SPEED); }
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