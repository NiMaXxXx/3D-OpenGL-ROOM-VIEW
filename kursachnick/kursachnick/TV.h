#ifndef TV_H
#define TV_H
#include "object.h"
using namespace std;
class TV : public virtual baseClass
{
public:
    TV();
    TV
    (
        int width,
        int height,
        int nrchannels,
        unsigned char* dat,
        glm::vec3   specular,
        float       shininess,
        const char* path
    );

    glm::vec3 size = glm::vec3(3.7f, 2.f, 3.9f);
    glm::vec3 sdvig = glm::vec3(0.2f, 1.f, -0.5f);


    void init(Shader& shader);
    glm::vec3 getAABBmax();
    glm::vec3 getAABBmin();

private:


    bool create();



};
#endif
