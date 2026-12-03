#include <vector>
#include <algorithm>
#include <string>
#include <exception>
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
    GLuint texture = 0;
    glm::vec3 specular = glm::vec3(0.0f);
    float shininess = 0.0f;
};

// OBJ indices are 1-based; this rejects malformed / negative / out-of-range tokens
// instead of letting std::stoi throw and terminate the program.
inline bool parseObjIndex(const std::string& token, unsigned int& out)
{
    if (token.empty())
        return false;

    try
    {
        std::size_t used = 0;
        long value = std::stol(token, &used);
        if (used != token.size() || value < 1)
            return false;

        out = static_cast<unsigned int>(value - 1);
        return true;
    }
    catch (const std::exception&)
    {
        return false;
    }
}

class baseClass
{
public:
    virtual ~baseClass();

    virtual const std::vector<glm::vec3>& getPoints();
    virtual const std::vector<glm::vec3>& getNormals();
    virtual       std::vector<std::vector<unsigned int>>& getIndexes();
    virtual const std::vector<glm::vec2>& getTextures();
    virtual const glm::vec3 getposition();
    virtual const glm::vec3 getangle();

    virtual void init(Shader& shader) = 0;
    virtual GLuint loadTexture(int channels);
    virtual void clear();
    void releaseGPU();
    virtual void insert(glm::vec3 point, glm::vec3 normal);
    virtual void Positiontocorpus(glm::vec3 cor);
    virtual void pose(const glm::vec3& position);
    virtual void setAngle(glm::vec3 amount);
    virtual void move(glm::vec3 amount);
    virtual void rotate(glm::vec3 amount);
    virtual void scaleToWindow(float a);
    virtual void update();
    float collisionRadius = 1.0f;
    struct MeshBuffers
    {
        GLuint vao = 0;
        GLuint points_vbo = 0;
        GLuint normals_vbo = 0;
        GLuint tex_vbo = 0;
        GLuint ebo = 0;
        GLsizei indexCount = 0;
    };
    std::vector<MeshBuffers> meshBuffers;
    bool gpuBuilt = false;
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
    glm::mat4                   computeModelMatrix() const;
    void                        computeWorldBounds(glm::vec3& outMin, glm::vec3& outMax);
    glm::vec3                   localMin = glm::vec3(0.0f);
    glm::vec3                   localMax = glm::vec3(0.0f);
    bool                        localBoundsReady = false;
    glm::vec3                   angle;
    unsigned char* data = nullptr;
    Material                    material;

    int                         WinWidth;
    int                         WinHeight;
    float                       koef = 1.0f;

    int                         nrChannels = 4;
    int                         i;

    GLuint                      uModel;
    GLuint                      uTexture;
    GLuint                      uSpecular;
    GLuint                      uShininess;
};
#endif // !1