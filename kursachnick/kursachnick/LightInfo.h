#pragma once

#include <glm/vec3.hpp>

using namespace std;

const int MAX_LIGHTS_AMOUNT = 10;

struct DirectionLight
{
    glm::vec3 direction;
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
};

struct PointLight
{
    glm::vec3 position;
    float constant;
    float linear;
    float quadratic;
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
};

struct SpotLight
{
    glm::vec3 position;
    glm::vec3 direction;
    float cutOff;
    float outerCutOff;
    float constant;
    float linear;
    float quadratic;
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
};

struct Lights
{
    DirectionLight directionLight;

    PointLight pointLights[MAX_LIGHTS_AMOUNT];
    int pointLightAmount;

    SpotLight spotLights[MAX_LIGHTS_AMOUNT];
    int spotLightAmount;
};

