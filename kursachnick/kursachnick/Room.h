#ifndef ROOM_H
#define ROOM_H
#include "object.h"
using namespace std;
class Room : public virtual baseClass
{
public:
    Room();
    Room
    (
        int width,
        int height,
        int nrchannels,
        unsigned char* dat,
        glm::vec3   specular,
        float       shininess,
        const char* path
    );

    glm::vec3 size = glm::vec3(0.f, 0.f, 0.f);
    glm::vec3 sdvig = glm::vec3(0.f, 0.f, 0.f);


    void init(Shader& shader);
    glm::vec3 getAABBmax();
    glm::vec3 getAABBmin();

private:


    bool create();



};
#endif
