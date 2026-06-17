#ifndef SOFA_H
#define SOFA_H
#include "object.h"
using namespace std;
class Sofa : public virtual baseClass
{
public:
    Sofa();
    Sofa
    (
        int width,
        int height,
        int nrchannels,
        unsigned char* dat,
        glm::vec3   specular,
        float       shininess,
        const char* path
    );

    glm::vec3 size = glm::vec3(6.9f, 3.17f, 3.02f); // glm::vec3(6.5f, 3.17f, 3.02f);
    glm::vec3 sdvig = glm::vec3(-1.f, 2.f, 1.f);


    void init(Shader& shader);
    glm::vec3 getAABBmax();
    glm::vec3 getAABBmin();

private:
    

    bool create();

    

};
#endif
