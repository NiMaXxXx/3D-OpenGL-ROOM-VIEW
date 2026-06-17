#version 400 core

in vec3 vertex_position;
in vec3 vertex_normal;
in vec2 vertex_texture; // Входной массив координат

uniform mat4 projection;
uniform mat4 view;
uniform mat4 model;

out vec3 normal;
out vec3 frag_pos;
out vec2 TexCoord; // Для передачи во фрагментный шейдер
out vec3 a_color;

void main()
{
    TexCoord = vertex_texture; // Копирование координат 
    normal = mat3(transpose(inverse(model))) * vertex_normal;
    frag_pos = vec3(model * vec4(vertex_position, 1.0));
    gl_Position = projection * view * model * vec4(vertex_position, 1.0);
    
}