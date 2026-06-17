#include <vector>
#include <algorithm>
#ifndef FIGURE_H
#define FIGURE_H


#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Shader.h"
#include <unordered_map>


using namespace std;
struct Material
{
    GLuint texture;
    glm::vec3 specular;
    float shininess;
};

class baseClass
{
public:
    virtual const std::vector<glm::vec3>& getPoints();
    virtual const std::vector<glm::vec3>& getNormals();
    virtual       std::vector<std::vector<unsigned int>>& getIndexes();
    virtual const std::vector<glm::vec2>& getTextures();
    virtual const glm::vec3 getposition();
    virtual const glm::vec3 getangle();

    virtual void init(Shader& shader) = 0;
    virtual GLuint loadTexture(int channels);
    virtual void clear();
    virtual void insert(glm::vec3 point, glm::vec3 normal);
    virtual void Positiontocorpus(glm::vec3 cor);
    virtual void pose(const glm::vec3& position);
    virtual void setAngle(glm::vec3 amount);
    virtual void move(glm::vec3 amount);
    virtual void rotate(glm::vec3 amount);
    virtual void scaleToWindow(float a);
    virtual void update();
    float collisionRadius = 1.0f;
    virtual glm::vec3 getAABBmax();
    virtual glm::vec3 getAABBmin();
    glm::vec3 size = glm::vec3(0.5f, 0.5f, 0.5f); // Размер объекта по умолчанию
    glm::vec3 sdvig = glm::vec3(0.5f, 0.5f, 0.5f);
    

protected:
    std::vector<glm::vec3>                      points;
    std::vector<glm::vec3>                      normals;
    std::vector<std::vector<unsigned int>>     indexes; // Вектор с массивами индексов
    std::vector<glm::vec2>                      textures;

    const char* pathh;
    glm::vec3                   position;
    glm::mat4                   model;
    glm::vec3                   angle;
    unsigned char* data;
    Material                    material;

    int                         WinWidth;
    int                         WinHeight;
    float                       koef;

    int                         nrChannels = 4;
    int                         i;

    GLuint                      uModel;
    GLuint                      uTexture;
    GLuint                      uSpecular;
    GLuint                      uShininess;
};
#endif // !1