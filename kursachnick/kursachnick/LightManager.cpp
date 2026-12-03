#include "LightManager.h"

LightManager::LightManager(Shader& shader)
    : shader(shader)
{
    lights.pointLightAmount = 0;
    lights.spotLightAmount = 0;
    for (int i = 0; i < MAX_LIGHTS_AMOUNT; ++i)
    {
        lights.pointLights[i].position = glm::vec3(0.0f);
        lights.pointLights[i].constant = 1.0f;
        lights.pointLights[i].linear = 0.0f;
        lights.pointLights[i].quadratic = 0.0f;
        lights.pointLights[i].ambient = glm::vec3(0.0f);
        lights.pointLights[i].diffuse = glm::vec3(0.0f);
        lights.pointLights[i].specular = glm::vec3(0.0f);

        lights.spotLights[i].position = glm::vec3(0.0f);
        lights.spotLights[i].direction = glm::vec3(0.0f, 0.0f, -1.0f);
        lights.spotLights[i].cutOff = 0.0f;
        lights.spotLights[i].outerCutOff = 0.0f;
        lights.spotLights[i].constant = 1.0f;
        lights.spotLights[i].linear = 0.0f;
        lights.spotLights[i].quadratic = 0.0f;
        lights.spotLights[i].ambient = glm::vec3(0.0f);
        lights.spotLights[i].diffuse = glm::vec3(0.0f);
        lights.spotLights[i].specular = glm::vec3(0.0f);
    }

    lights.directionLight.direction = glm::vec3(-0.5f, -0.866f, -0.5f);
    lights.directionLight.ambient = glm::vec3(0.0f, 0.0f, 0.0f);
    lights.directionLight.diffuse = glm::vec3(0.0f, 0.0f, 0.0f);
    lights.directionLight.specular = glm::vec3(0.0f, 0.0f, 0.0f);
}

void LightManager::addPointLight(const glm::vec3& position,
    const glm::vec3& ambient,
    const glm::vec3& diffuse,
    const glm::vec3& specular
)
{
    if (lights.pointLightAmount < MAX_LIGHTS_AMOUNT)
    {
        PointLight pointLight;
        pointLight.position = position;
        pointLight.constant = 1.0f;
        pointLight.linear = 0.09f;
        pointLight.quadratic = 0.032f;
        pointLight.position = position;
        pointLight.ambient = ambient;
        pointLight.diffuse = diffuse;
        pointLight.specular = specular;

        lights.pointLights[lights.pointLightAmount] = pointLight;
        lights.pointLightAmount++;
    }
}
void LightManager::addSpotLight(const glm::vec3& position, const glm::vec3& ambient,
    const glm::vec3& diffuse,
    const glm::vec3& specular,
    const glm::vec3& direction
)
{
    if (lights.spotLightAmount < MAX_LIGHTS_AMOUNT)
    {
        SpotLight spotLight;
        spotLight.cutOff = glm::cos(glm::radians(20.0f));
        spotLight.outerCutOff = glm::cos(glm::radians(30.0f));
        spotLight.constant = 0.9f;
        spotLight.linear = 0.105f;
        spotLight.quadratic = 0.0045f;
        spotLight.position = position;
        spotLight.ambient = ambient;
        spotLight.diffuse = diffuse;
        spotLight.specular = specular;
        spotLight.direction = direction;

        lights.spotLights[lights.spotLightAmount] = spotLight;
        lights.spotLightAmount++;
    }
}

void LightManager::update()
{
    glUniform3f(glGetUniformLocation(shader.getProgram(), "lights.dir_light.direction"),
        lights.directionLight.direction.x,
        lights.directionLight.direction.y,
        lights.directionLight.direction.z);
    glUniform3f(glGetUniformLocation(shader.getProgram(), "lights.dir_light.ambient"),
        lights.directionLight.ambient.x,
        lights.directionLight.ambient.y,
        lights.directionLight.ambient.z);
    glUniform3f(glGetUniformLocation(shader.getProgram(), "lights.dir_light.diffuse"),
        lights.directionLight.diffuse.x,
        lights.directionLight.diffuse.y,
        lights.directionLight.diffuse.z);
    glUniform3f(glGetUniformLocation(shader.getProgram(), "lights.dir_light.specular"),
        lights.directionLight.specular.x,
        lights.directionLight.specular.y,
        lights.directionLight.specular.z);

    for (int i = 0; i < lights.pointLightAmount; i++)
    {
        const PointLight& pointLight = lights.pointLights[i];
        std::string prefix = "lights.point_lights[" + std::to_string(i) + "].";
        glUniform3f(glGetUniformLocation(shader.getProgram(), (prefix + "position").c_str()), pointLight.position.x, pointLight.position.y, pointLight.position.z);
        glUniform1f(glGetUniformLocation(shader.getProgram(), (prefix + "constant").c_str()), pointLight.constant);
        glUniform1f(glGetUniformLocation(shader.getProgram(), (prefix + "linear").c_str()), pointLight.linear);
        glUniform1f(glGetUniformLocation(shader.getProgram(), (prefix + "quadratic").c_str()), pointLight.quadratic);
        glUniform3f(glGetUniformLocation(shader.getProgram(), (prefix + "ambient").c_str()), pointLight.ambient.x, pointLight.ambient.y, pointLight.ambient.z);
        glUniform3f(glGetUniformLocation(shader.getProgram(), (prefix + "diffuse").c_str()), pointLight.diffuse.x, pointLight.diffuse.y, pointLight.diffuse.z);
        glUniform3f(glGetUniformLocation(shader.getProgram(), (prefix + "specular").c_str()), pointLight.specular.x, pointLight.specular.y, pointLight.specular.z);
    }
    glUniform1i(glGetUniformLocation(shader.getProgram(), "point_lights_amount"), lights.pointLightAmount);

    for (int i = 0; i < lights.spotLightAmount; i++)
    {
        const SpotLight& spotLight = lights.spotLights[i];
        std::string prefix = "lights.spot_lights[" + std::to_string(i) + "].";
        glUniform3f(glGetUniformLocation(shader.getProgram(), (prefix + "position").c_str()), spotLight.position.x, spotLight.position.y, spotLight.position.z);
        glUniform3f(glGetUniformLocation(shader.getProgram(), (prefix + "direction").c_str()), spotLight.direction.x, spotLight.direction.y, spotLight.direction.z);
        glUniform1f(glGetUniformLocation(shader.getProgram(), (prefix + "cutOff").c_str()), spotLight.cutOff);
        glUniform1f(glGetUniformLocation(shader.getProgram(), (prefix + "outerCutOff").c_str()), spotLight.outerCutOff);
        glUniform1f(glGetUniformLocation(shader.getProgram(), (prefix + "constant").c_str()), spotLight.constant);
        glUniform1f(glGetUniformLocation(shader.getProgram(), (prefix + "linear").c_str()), spotLight.linear);
        glUniform1f(glGetUniformLocation(shader.getProgram(), (prefix + "quadratic").c_str()), spotLight.quadratic);
        glUniform3f(glGetUniformLocation(shader.getProgram(), (prefix + "ambient").c_str()), spotLight.ambient.x, spotLight.ambient.y, spotLight.ambient.z);
        glUniform3f(glGetUniformLocation(shader.getProgram(), (prefix + "diffuse").c_str()), spotLight.diffuse.x, spotLight.diffuse.y, spotLight.diffuse.z);
        glUniform3f(glGetUniformLocation(shader.getProgram(), (prefix + "specular").c_str()), spotLight.specular.x, spotLight.specular.y, spotLight.specular.z);
    }
    glUniform1i(glGetUniformLocation(shader.getProgram(), "spot_lights_amount"), lights.spotLightAmount);
}
