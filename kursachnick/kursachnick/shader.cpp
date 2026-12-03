#include "Shader.h"
#include "resources.h"

void checkShaderCompileErrors(GLuint shader);

Shader::Shader()
{
    vertex = glCreateShader(GL_VERTEX_SHADER);
    fragment = glCreateShader(GL_FRAGMENT_SHADER);
    program = glCreateProgram();

    const std::string vertPath = findResource("source/vs.glsl");
    load(vertPath.c_str());
    const char* vert = res.c_str();

    glShaderSource(vertex, 1, &vert, NULL);
    glCompileShader(vertex);
    checkShaderCompileErrors(vertex);

    const std::string fragPath = findResource("source/fs.glsl");
    load(fragPath.c_str());
    const char* frag = res.c_str();

    glShaderSource(fragment, 1, &frag, NULL);
    glCompileShader(fragment);
    checkShaderCompileErrors(fragment);

    glAttachShader(program, vertex);
    glAttachShader(program, fragment);

    glBindAttribLocation(program, 0, "vertex_position");
    glBindAttribLocation(program, 1, "vertex_normal");
    glBindAttribLocation(program, 2, "vertex_texture");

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
    if (!file.is_open())
    {
        std::cerr << "ERROR::SHADER::FILE_NOT_FOUND: " << filename << std::endl;
        return;
    }

    std::stringstream stream;
    stream << file.rdbuf();
    res = stream.str();
    file.close();
}

void Shader::update()
{
    checkShaderCompileErrors(fragment);
    checkShaderCompileErrors(vertex);
}
