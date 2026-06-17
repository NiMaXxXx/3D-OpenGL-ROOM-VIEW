#version 400 core

in vec3 normal;
in vec3 frag_pos;
in vec2 TexCoord;
in vec3 a_color;
uniform vec3 cam_pos;

out vec4 frag_colour;
// ÌÎÄÅÐÍÈÇÀÖÈß ÑÒÐÓÊÒÓÐÛ ÌÀÒÅÐÈÀËÀ
struct Material
{
    sampler2D texture; // ÇÀÌÅÍÀ ÍÀ sampler2D ÄËß ÏÎËÓ×ÅÍÈß ÖÂÅÒÀ ÔÐÀÃÌÅÍÒÀ Ñ Ó×ÅÒÎÌ ÔÈËÜÒÐÀÖÈÈ È ÒÅÊÑÒÓÐÍÛÕ ÊÎÎÐÄÈÍÀÒ
    sampler2D specularmap; // ÊÀÐÒÀ ÎÒÐÀÆÅÍÈÉ
    float shininess;
};
uniform Material material;

struct DirectionLight
{
    vec3 direction;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

struct PointLight
{
    vec3 position;

    float constant;
    float linear;
    float quadratic;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

struct SpotLight
{
    vec3 position;
    vec3 direction;

    float cutOff;
    float outerCutOff;

    float constant;
    float linear;
    float quadratic;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

const int MAX_LIGHTS_AMOUNT = 10;
struct Lights
{
    DirectionLight dir_light;

    PointLight point_lights[MAX_LIGHTS_AMOUNT];
    int point_lights_amount;

    SpotLight spot_lights[MAX_LIGHTS_AMOUNT];
    int spot_lights_amount;
};
uniform Lights lights;

vec3 CalculateDirectionLight(DirectionLight dir_light, vec3 normal, vec3 view_dir)
{
    vec3 light_dir = normalize(-dir_light.direction);
    float diff = max(dot(normal, light_dir), 0.0);
    vec3 reflect_dir = reflect(-light_dir, normal);
    float spec = pow(max(dot(view_dir, reflect_dir), 0.0), material.shininess);
    vec3 ambient = dir_light.ambient * vec3(texture(material.texture,TexCoord));
    vec3 diffuse = dir_light.diffuse * diff * vec3(texture(material.texture,TexCoord));
    vec3 specular = dir_light.specular * spec * vec3(texture(material.specularmap,TexCoord));

    return (ambient + diffuse + specular);
}

vec3 CalculatePointLight(PointLight point_light, vec3 normal, vec3 frag_pos, vec3 view_dir)
{
    vec3 light_dir = normalize(point_light.position - frag_pos);
    float diff = max(dot(normal, light_dir), 0.0);
    vec3 reflect_dir = reflect(-light_dir, normal);
    float spec = pow(max(dot(view_dir, reflect_dir), 0.0), material.shininess);
    float distance = length(point_light.position - frag_pos);
    float attenuation = 1.0 / (point_light.constant + point_light.linear * distance + point_light.quadratic * (distance * distance));

    vec3 ambient = point_light.ambient * vec3(texture(material.texture,TexCoord));
    vec3 diffuse = point_light.diffuse * diff * vec3(texture(material.texture,TexCoord));
    vec3 specular = point_light.specular * spec * vec3(texture(material.specularmap,TexCoord));

    ambient *= attenuation;
    diffuse *= attenuation;
    specular *= attenuation;

    return (ambient + diffuse + specular);
}

vec3 CalculateSpotLight(SpotLight spot_light, vec3 normal, vec3 frag_pos, vec3 view_dir)
{
    vec3 light_dir = normalize(spot_light.position - frag_pos);
    vec3 result;

    float theta = dot(light_dir, normalize(-spot_light.direction));
    if (theta > spot_light.cutOff)
    {
        vec3 ambient = spot_light.ambient * vec3(texture(material.texture,TexCoord));
        vec3 norm = normalize(normal);
        float diff = max(dot(norm, light_dir), 0.0);
        vec3 diffuse = spot_light.diffuse * diff * vec3(texture(material.texture,TexCoord));

        vec3 view_dir = normalize(cam_pos - frag_pos);
        vec3 reflect_dir = reflect(-light_dir, norm);
        float spec = pow (max(dot(view_dir, reflect_dir), 0.0), material.shininess);
        vec3 specular = spot_light.specular * spec * vec3(texture(material.specularmap,TexCoord));

        float distance = length (spot_light.position - frag_pos);
        float attenuation = 1.0 / (spot_light.constant + spot_light.linear * distance + spot_light.quadratic * (distance * distance));

        diffuse *= attenuation;
        specular *= attenuation;

        result = ambient + diffuse + specular;
    }
    else { result = spot_light.ambient * vec3(texture(material.texture,TexCoord)); }

    return result;
}

void main()
{
    vec3 norm = normalize(normal);
    vec3 view_dir = normalize(cam_pos - frag_pos);

    vec3 result = CalculateDirectionLight(lights.dir_light, norm, view_dir);
    for (int i = 0; i < lights.point_lights_amount; i++) { result += CalculatePointLight(lights.point_lights[i], norm, frag_pos, view_dir); }
    for (int i = 0; i < lights.spot_lights_amount; i++) { result += CalculateSpotLight(lights.spot_lights[i], norm, frag_pos, view_dir); }
    
    frag_colour = vec4(result, 1.0);
}
