#ifndef Comod_H
#define Comod_H
#include "object.h"
using namespace std;
class Comod : public virtual baseClass
{
public:
    Comod();
    Comod
    (
        int width,
        int height,
        int nrchannels,
        unsigned char* dat,
        glm::vec3   specular,
        float       shininess,
        const char* path
    );

    glm::vec3 size = glm::vec3(3.f, 3.f, 5.72f); 
    glm::vec3 sdvig = glm::vec3(-1.f, 2.f, -0.2f);


    void init(Shader& shader);
    glm::vec3 getAABBmax();
    glm::vec3 getAABBmin();

private:


    bool create();



};
#endif
