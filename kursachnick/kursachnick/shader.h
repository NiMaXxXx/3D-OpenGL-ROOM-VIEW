#pragma once

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <GL/glew.h>
#include <GLFW/glfw3.h>

using namespace std;
class Shader
{
public:
    Shader();
    ~Shader();

    const GLuint& getProgram() const;

    void update();

private:
    GLuint vertex;
    GLuint fragment;
    GLuint program;

    std::string res;
    void load(const char* filename);
};