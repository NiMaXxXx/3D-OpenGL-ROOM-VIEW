#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <GL/gl.h>
#include <glm/glm.hpp>
#include <iostream>
#include <string>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "shader.h"
#include "camera.h"
#include "Drawler.h"
#include "LightManager.h"
#include "ALL.h"

int nrChannels;

int main(void)
{
    GLFWwindow* window = nullptr;

    /* Initialize the library */
    if (!glfwInit())
        return -1;

    /* Create a windowed mode window and its OpenGL context */
    window = glfwCreateWindow(1280, 720, "Room", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    glewExperimental = GL_TRUE;

    if (glewInit() != GLEW_OK) {
        std::cerr << "GLEW init error" << std::endl;
        return -1;
    }

    int sw = 0,
        sh = 0,
        sboxw = 0,
        sboxh = 0,
        lw = 0,
        lh = 0,
        cw = 0,
        ch = 0,
        rw = 0,
        rh = 0,
        ph = 0,
        pw = 0,
        tw = 0,
        th = 0,
        t2w = 0,
        t2h = 0,
        ww = 0,
        wh = 0;

    // Ресурсы ищутся относительно рабочей папки (см. resources.h), поэтому
    // абсолютных путей с чужого компьютера больше нет.
    unsigned char* st = stbi_load(findResource("source/sofa.jpg").c_str(), &sw, &sh, &nrChannels, 0);
    unsigned char* lt = stbi_load(findResource("source/torsher.jpg").c_str(), &lw, &lh, &nrChannels, 0);
    unsigned char* ct = stbi_load(findResource("source/comod.jpg").c_str(), &cw, &ch, &nrChannels, 0);
    unsigned char* rt = stbi_load(findResource("source/roomtex2.jpg").c_str(), &rw, &rh, &nrChannels, 0);
    unsigned char* pt = stbi_load(findResource("source/pictex.png").c_str(), &pw, &ph, &nrChannels, 0);
    unsigned char* tvt = stbi_load(findResource("source/textv.png").c_str(), &tw, &th, &nrChannels, 0);
    unsigned char* tabletv = stbi_load(findResource("source/tabletv.jpg").c_str(), &t2w, &t2h, &nrChannels, 0);
    unsigned char* wt = stbi_load(findResource("source/wardrobetex.jpg").c_str(), &ww, &wh, &nrChannels, 0);

    const std::string so = findResource("source/sofa2.obj");
    const std::string lo = findResource("source/lamp.obj");
    const std::string co = findResource("source/comod.obj");
    const std::string ro = findResource("source/room.obj");
    const std::string po = findResource("source/picture.obj");
    const std::string tvo = findResource("source/newTV.obj");
    const std::string tabletvo = findResource("source/tabletv.obj");
    const std::string wo = findResource("source/Wardrobe.obj");

    Drawer main(window);
    Shader shader;
    Camera camera(window, shader);
    Input move(window, camera);
    LightManager lights(shader);

    baseClass* sofa = new Sofa(sw, sh, nrChannels, st, vec3(0.5f, 0.5f, 0.5f), 1.0f, so.c_str());
    baseClass* lamp = new Lamp(lw, lh, nrChannels, lt, vec3(0.f, 0.f, 0.f), 1.0f, lo.c_str());
    baseClass* comod = new Comod(cw, ch, nrChannels, ct, vec3(0.f, 0.f, 0.f), 32.f, co.c_str());
    baseClass* room = new Room(rw, rh, nrChannels, rt, vec3(0.f, 0.f, 0.f), 2.f, ro.c_str());
    baseClass* picture = new Picture(pw, ph, nrChannels, pt, vec3(0.f, 0.f, 0.f), 32.f, po.c_str());
    baseClass* tv = new TV(tw, th, nrChannels, tvt, vec3(0.f, 0.f, 0.f), 32.f, tvo.c_str());
    baseClass* undertv = new TV(t2w, t2h, nrChannels, tabletv, vec3(0.f, 0.f, 0.f), 32.f, tabletvo.c_str());
    baseClass* ward = new Sofa(ww, wh, nrChannels, wt, vec3(0.f, 0.f, 0.f), 32.f, wo.c_str());

    sofa->init(shader); sofa->pose(vec3(1.f, 0.f, 7.f)); sofa->scaleToWindow(0.85f);
    lamp->init(shader); lamp->pose(vec3(5.5f, 0.f, 9.f)); lamp->scaleToWindow(0.42f);
    comod->init(shader); comod->pose(vec3(9.4f, 0.f, 3.f)); comod->scaleToWindow(0.7f); comod->rotate(vec3(0.f, 180.f, 0.f));
    room->init(shader); room->pose(vec3(0.f, -0.2f, 0.f)); room->scaleToWindow(0.7f); room->rotate(vec3(0.f, -90.f, 0.f));
    picture->init(shader); picture->pose(vec3(9.3f, 2.5f, 3.f)); picture->scaleToWindow(1.f); picture->rotate(vec3(15.f, -90.f, 0.f));
    tv->init(shader); tv->pose(vec3(0.f, 1.f, 0.5f)); tv->scaleToWindow(0.5f); tv->rotate(vec3(0.f, -90.f, 0.f));
    undertv->init(shader); undertv->pose(vec3(0.4f, 0.f, 0.f)); undertv->scaleToWindow(1.9f);
    ward->init(shader); ward->pose(vec3(-7.8f, 0.f, -8.7f)); ward->scaleToWindow(2.2f);

    vector<baseClass*> objects;
    objects.push_back(sofa);
    objects.push_back(lamp);
    objects.push_back(comod);
    objects.push_back(room);
    objects.push_back(picture);
    objects.push_back(tv);
    objects.push_back(undertv);
    objects.push_back(ward);

    // Solid colliders for the camera (the room is the boundary, the picture is on the wall).
    vector<baseClass*> colliders;
    colliders.push_back(sofa);
    colliders.push_back(lamp);
    colliders.push_back(comod);
    colliders.push_back(tv);
    colliders.push_back(undertv);
    colliders.push_back(ward);

    // Walkable area = room interior.
    camera.setBounds(room->getAABBmin(), room->getAABBmax());

    lights.addSpotLight(glm::vec3(lamp->getposition().x - 1.f, lamp->getposition().y + 6.88f, lamp->getposition().z - 0.6f), glm::vec3(0.5f, 0.55f, 0.5f), glm::vec3(0.7f, 0.8f, 0.9f), glm::vec3(0.6f, 0.7f, 0.6f), glm::vec3(0.1f, -1.0f, 0.0f));
    lights.addPointLight(vec3(0.f, 8.f, 0.f), glm::vec3(0.7f, 0.8f, 0.9f), glm::vec3(0.7f, 0.8f, 0.9f), glm::vec3(0.0f, 0.0f, 0.0f));

    /* Loop until the user closes the window */
    while (!glfwWindowShouldClose(window))
    {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        move.update(colliders);
        camera.update();
        lights.update();
        main.render(objects);
    }

    // Release the scene: textures, VAO/VBO/EBO and the stb image buffers.
    for (baseClass* object : objects)
        delete object;

    objects.clear();
    colliders.clear();

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
