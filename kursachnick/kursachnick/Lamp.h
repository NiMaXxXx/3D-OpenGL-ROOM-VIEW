#ifndef LAMP_H
#define LAMP_H
#include "object.h"
using namespace std;
class Lamp : public virtual baseClass
{
public:
    Lamp();
    Lamp
    (
        int width,
        int height,
        int nrchannels,
        unsigned char* dat,
        glm::vec3   specular,
        float       shininess,
        const char* path
    );

    glm::vec3 size = glm::vec3(1.f, 2.17f, 1.5f); // glm::vec3(6.5f, 3.17f, 3.02f);
    glm::vec3 sdvig = glm::vec3(-0.9f, 2.f, 0.f);


    void init(Shader& shader);
    glm::vec3 getAABBmax();
    glm::vec3 getAABBmin();

private:


    bool create();



};
#endif

