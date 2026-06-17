#include "Shader.h"

Shader::Shader()
{
    vertex = glCreateShader(GL_VERTEX_SHADER);
    fragment = glCreateShader(GL_FRAGMENT_SHADER);
    program = glCreateProgram();

    load("C:/Users/яна солях/Desktop/курсач/source/vs.glsl");
    const char* vert = res.c_str();
    
    glShaderSource(vertex, 1, &vert, NULL);
    glCompileShader(vertex);
    

    load("C:/Users/яна солях/Desktop/курсач/source/fs.glsl");
    const char* frag = res.c_str();
    
    glShaderSource(fragment, 1, &frag, NULL);
    glCompileShader(fragment);
    

    glAttachShader(program, vertex);
    glAttachShader(program, fragment);
    
    glBindAttribLocation(program, 0, "vertex_position");
    glBindAttribLocation(program, 1, "vertex_normal");

    glLinkProgram(program);

    GLint success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success)
    {
        GLchar infoLog[512];
        glGetProgramInfoLog(program, 512, NULL, infoLog);
        std::cerr << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
    }

    glUseProgram(program);
}
Shader::~Shader()
{
    glDeleteProgram(program);
    glDeleteShader(vertex);
    glDeleteShader(fragment);
}

const GLuint& Shader::getProgram() const { return program; }

void checkShaderCompileErrors(GLuint shader)
{
    GLint success;
    GLchar infoLog[512];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(shader, 512, NULL, infoLog);
        std::cerr << "ERROR::SHADER::COMPILATION_FAILED\n" << infoLog << std::endl;
    }
    
}

void Shader::load(const char* filename)
{
    std::ifstream file(filename, std::ios::in);
    if (file.is_open())
    {
        std::stringstream stream;
        stream << file.rdbuf();
        res = stream.str();
        file.close();
    }
    
}

void Shader::update() { checkShaderCompileErrors(fragment); checkShaderCompileErrors(vertex);
}
