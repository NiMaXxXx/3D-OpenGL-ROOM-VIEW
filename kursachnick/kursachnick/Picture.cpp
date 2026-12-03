#include "Picture.h"


struct Vertex {
    glm::vec3 position;
    glm::vec2 textureCoord;
    glm::vec3 normal;

    bool operator==(const Vertex& other) const {
        return position == other.position && textureCoord == other.textureCoord && normal == other.normal;
    }
};






namespace std {
    template<> struct hash<Vertex> {
        size_t operator()(const Vertex& vertex) const {
            return ((hash<float>()(vertex.position.x) ^ (hash<float>()(vertex.position.y) << 1)) >> 1) ^
                (hash<float>()(vertex.position.z) ^ (hash<float>()(vertex.textureCoord.x) << 1)) ^
                (hash<float>()(vertex.textureCoord.y) ^ (hash<float>()(vertex.normal.x) << 1)) ^
                (hash<float>()(vertex.normal.y) ^ (hash<float>()(vertex.normal.z) << 1));
        }
    };
}

Picture::Picture
(
    int width,
    int height,
    int nrchannels,
    unsigned char* dat,
    glm::vec3   specular,
    float       shininess,
    const char* path
)
{
    indexes.push_back({});
    position = glm::vec3(0.0f, 0.0f, 0.0f);
    angle = glm::vec3(0.0f, 0.0f, 0.0f);
    model = glm::mat4(1.0f);
    WinWidth = width;
    WinHeight = height;
    nrChannels = nrchannels;
    data = dat;
    loadTexture(nrChannels);
    material.specular = specular;
    material.shininess = shininess;
    pathh = path;


}





void Picture::init(Shader& shader)
{
    uModel = glGetUniformLocation(shader.getProgram(), "model");
    uTexture = glGetUniformLocation(shader.getProgram(), "material.texture");
    uSpecular = glGetUniformLocation(shader.getProgram(), "material.specular");
    uShininess = glGetUniformLocation(shader.getProgram(), "material.shininess");
    glUniform1i(uTexture, 0);
    if (create())
    {
        std::cout << "Number of vertices: " << points.size() << std::endl;
    }
}



bool Picture::create() {
    std::ifstream file(pathh);
    if (!file.is_open()) {
        std::cerr << "Error: Unable to open file " << pathh << std::endl;
        return false;
    }

    std::vector<glm::vec3> tempPoints;
    std::vector<glm::vec3> tempNormals;
    std::vector<glm::vec2> tempTextures;
    std::unordered_map<Vertex, unsigned int> uniqueVertices;
    int textureIndex = -1;

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream lineStream(line);
        std::string prefix;
        lineStream >> prefix;

        if (prefix == "v") {
            // Vertex position
            glm::vec3 vertex;
            lineStream >> vertex.x >> vertex.y >> vertex.z;
            tempPoints.push_back(vertex);
        }
        else if (prefix == "vn") {
            // Vertex normal
            glm::vec3 normal;
            lineStream >> normal.x >> normal.y >> normal.z;
            tempNormals.push_back(normal);
        }
        else if (prefix == "vt") {
            // Texture coordinate
            glm::vec2 texture;
            lineStream >> texture.x >> texture.y;
            texture.y = 1.0f - texture.y; // Flip Y coordinate
            tempTextures.push_back(texture);
        }
        else if (prefix == "usemtl") {
            textureIndex++;
            if (textureIndex >= indexes.size()) {
                indexes.push_back({}); // Добавить новый вектор для нового материала
            }
        }
        else if (prefix == "f") {
            if (tempPoints.empty() || tempTextures.empty() || tempNormals.empty()) {
                std::cerr << "Ошибка: отсутствуют данные вершин, текстур или нормалей!" << std::endl;
                continue;
            }

            std::string vertexData;
            std::vector<unsigned int> faceIndexes;

            while (lineStream >> vertexData) {
                std::istringstream vertexStream(vertexData);
                std::string vertexIndex, textureIndexStr, normalIndexStr;

                std::getline(vertexStream, vertexIndex, '/');
                std::getline(vertexStream, textureIndexStr, '/');
                std::getline(vertexStream, normalIndexStr, '/');

                unsigned int vIdx = 0, vtIdx = 0, vnIdx = 0;
                if (!parseObjIndex(vertexIndex, vIdx) ||
                    (!textureIndexStr.empty() && !parseObjIndex(textureIndexStr, vtIdx)) ||
                    (!normalIndexStr.empty() && !parseObjIndex(normalIndexStr, vnIdx)))
                {
                    std::cerr << "Warning: bad OBJ index in face, skipping" << std::endl;
                    continue;
                }

                if (vIdx >= tempPoints.size() || vtIdx >= tempTextures.size() || vnIdx >= tempNormals.size()) {
                    std::cerr << "Ошибка: некорректные индексы в файле!" << std::endl;
                    continue;
                }

                Vertex vertex = { tempPoints[vIdx], tempTextures[vtIdx], tempNormals[vnIdx] };

                if (uniqueVertices.count(vertex) == 0) {
                    uniqueVertices[vertex] = static_cast<unsigned int>(points.size());
                    points.push_back(vertex.position);
                    textures.push_back(vertex.textureCoord);
                    normals.push_back(vertex.normal);
                }

                faceIndexes.push_back(uniqueVertices[vertex]);
            }

            if (faceIndexes.size() < 3) {
                std::cerr << "Ошибка: грань имеет меньше 3 вершин!" << std::endl;
                continue;
            }

            if (textureIndex < 0) textureIndex = 0;
            for (size_t i = 1; i < faceIndexes.size() - 1; ++i) {
                indexes[textureIndex].push_back(faceIndexes[0]);
                indexes[textureIndex].push_back(faceIndexes[i]);
                indexes[textureIndex].push_back(faceIndexes[i + 1]);
            }
        }
    }

    return true;
}

glm::vec3 Picture::getAABBmin()
{
    return baseClass::getAABBmin();
}

glm::vec3 Picture::getAABBmax()
{
    return baseClass::getAABBmax();
}
