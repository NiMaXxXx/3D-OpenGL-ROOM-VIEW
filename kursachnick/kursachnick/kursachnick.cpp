#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <GL/gl.h>
#include <glm/glm.hpp>
#include <iostream>
#include "shader.h"
#include "camera.h"

#include "Drawler.h"

#include "LightManager.h"
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#define STB_IMAGE_IMPLEMENTATION
#define PI 3.14159265358979323846f
#include "C:/Users/яна солях/Desktop/курсач/kursachnick/packages/Repos/stb_image.h"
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
        cerr << "error" << endl;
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


    unsigned char* st = stbi_load("C:/Users/яна солях/Desktop/курсач/source/sofa.jpg", &sw, &sh, &nrChannels, 0);
    unsigned char* lt = stbi_load("C:/Users/яна солях/Desktop/курсач/source/torsher.jpg", &lw, &lh, &nrChannels, 0);
    unsigned char* ct = stbi_load("C:/Users/яна солях/Desktop/курсач/source/comod.jpg", &cw, &ch, &nrChannels, 0);
    unsigned char* rt = stbi_load("C:/Users/яна солях/Desktop/курсач/source/roomtex2.jpg", &rw, &rh, &nrChannels, 0);
    unsigned char* pt = stbi_load("C:/Users/яна солях/Desktop/курсач/source/pictex.png", &pw, &ph, &nrChannels, 0);
    unsigned char* tvt = stbi_load("C:/Users/яна солях/Desktop/курсач/source/textv.png", &tw, &th, &nrChannels, 0);
    unsigned char* tabletv = stbi_load("C:/Users/яна солях/Desktop/курсач/source/tabletv.jpg", &t2w, &t2h, &nrChannels, 0);
    unsigned char* wt = stbi_load("C:/Users/яна солях/Desktop/курсач/source/wardrobetex.jpg", &ww, &wh, &nrChannels, 0);

    const char* so = "C:/Users/яна солях/Desktop/курсач/source/sofa2.obj";
    const char* lo = "C:/Users/яна солях/Desktop/курсач/source/lamp.obj";
    const char* co = "C:/Users/яна солях/Desktop/курсач/source/comod.obj";
    const char* ro = "C:/Users/яна солях/Desktop/курсач/source/room.obj";
    const char* po = "C:/Users/яна солях/Desktop/курсач/source/picture.obj";
    const char* tvo = "C:/Users/яна солях/Desktop/курсач/source/newTV.obj";
    const char* tabletvo = "C:/Users/яна солях/Desktop/курсач/source/tabletv.obj";
    const char* wo = "C:/Users/яна солях/Desktop/курсач/source/Wardrobe.obj";

    Drawer main(window);
    Shader shader;
    Camera camera(window, shader);
    Input move(window, camera);
    LightManager lights(shader);
    
    
    
    baseClass* sofa = new Sofa(sw, sh, nrChannels, st, vec3(15.9f, 5.9f, 5.9f), 1.0f, so);
    baseClass* lamp = new Lamp(lw, lh, nrChannels, lt, vec3(0.f, 0.f, 0.f), 1.0f, lo);
    baseClass* comod = new Comod(cw, ch, nrChannels, ct, vec3(0.f, 0.f, 0.f), 32.f, co);
    baseClass* room = new Room(rw, rh, nrChannels, rt, vec3(0.f, 0.f, 0.f), 2.f, ro);
    baseClass* picture = new Picture(pw, ph, nrChannels, pt, vec3(0.f, 0.f, 0.f), 32.f, po);
    baseClass* tv = new TV(tw, th, nrChannels, tvt, vec3(0.f, 0.f, 0.f), 32.f, tvo);
    baseClass* undertv = new TV(t2w, t2h, nrChannels, tabletv, vec3(0.f, 0.f, 0.f), 32.f, tabletvo);
    baseClass* ward = new Sofa(ww, wh, nrChannels, wt, vec3(0.f, 0.f, 0.f), 32.f, wo);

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
    
    lights.addSpotLight(glm::vec3(lamp->getposition().x - 1.f, lamp->getposition().y + 6.88f, lamp->getposition().z - 0.6f), glm::vec3(0.5f, 0.55f, 0.5f), glm::vec3(0.7f, 0.8f, 0.9f), glm::vec3(0.6f, 0.7f, 0.6f), glm::vec3(0.1f, -1.0f, 0.0f));
    lights.addPointLight(vec3(0.f, 8.f, 0.f), glm::vec3(0.7f, 0.8f, 0.9f), glm::vec3(0.7f, 0.8f, 0.9f), glm::vec3(0.0f, 0.0f, 0.0f));
    /* Loop until the user closes the window */
    while (!glfwWindowShouldClose(window))
    {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glEnable(GL_DEPTH_TEST);

        move.update(objects);
        camera.update();
        lights.update();
        main.render(objects);
        shader.update();

        
        
    }

    glfwTerminate();
    return 0;
}
