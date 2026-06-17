#pragma once

#include <vector>

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Shader.h"
#include "LightInfo.h"
using namespace std;

class LightManager
{
public:
    LightManager(Shader& shader);

    void addPointLight(const glm::vec3& position, const glm::vec3& ambient,
        const glm::vec3& diffuse,
        const glm::vec3& specular);
    void addSpotLight(const glm::vec3& position, const glm::vec3& ambient,
        const glm::vec3& diffuse,
        const glm::vec3& specular,
        const glm::vec3& direction);

    void update();

private:
    Shader& shader;

    Lights lights;
};

