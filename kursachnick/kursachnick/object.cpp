#include "object.h"
#include "stb_image.h"

#include <cmath>

namespace
{
    float normalizeAngle(float degrees)
    {
        degrees = std::fmod(degrees + 180.0f, 360.0f);
        if (degrees < 0.0f)
            degrees += 360.0f;
        return degrees - 180.0f;
    }
}


baseClass::~baseClass()
{
    releaseGPU();
}

void baseClass::releaseGPU()
{
    for (auto& m : meshBuffers)
    {
        if (m.ebo)         glDeleteBuffers(1, &m.ebo);
        if (m.points_vbo)  glDeleteBuffers(1, &m.points_vbo);
        if (m.normals_vbo) glDeleteBuffers(1, &m.normals_vbo);
        if (m.tex_vbo)     glDeleteBuffers(1, &m.tex_vbo);
        if (m.vao)         glDeleteVertexArrays(1, &m.vao);
    }
    meshBuffers.clear();
    gpuBuilt = false;

    if (material.texture)
    {
        glDeleteTextures(1, &material.texture);
        material.texture = 0;
    }

    if (data)
    {
        stbi_image_free(data);
        data = nullptr; // CPU copy is no longer needed after the upload
    }
}



const std::vector<glm::vec3>& baseClass::getPoints() { return points; }
const std::vector<glm::vec3>& baseClass::getNormals() { return normals; }
std::vector<std::vector<unsigned int>>& baseClass::getIndexes() { return indexes; }
const std::vector<glm::vec2>& baseClass::getTextures() { return textures; }
const glm::vec3 baseClass::getposition() { return position; }
const glm::vec3 baseClass::getangle() { return angle; }

void baseClass::clear()
{
    points.clear();
    normals.clear();
    textures.clear();
}
void baseClass::insert(glm::vec3 point, glm::vec3 normal)
{
    points.push_back(point);
    normals.push_back(normal);
}
GLuint baseClass::loadTexture(int channels)
{
    
    glGenTextures(1, &material.texture); // цемепюжхъ смхйюкэмнцн хлемх рейярспш (йнкхвеярбн хдемрхтхйюрнпнб х люяяхб)
    glBindTexture(GL_TEXTURE_2D, material.texture); // оепбхвмне ябъгшбюмхе (жекебни назейр х хдемрхтхйюрнп рейярспш)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT); // сярюмнбйю пефхлю лнгюхвмнцн мюкнфемхъ (брнпни оюпюлерп - няэ рейярспмшу йннпдхмюр, рперхи оюпюлерп - рпеаселши пефхл)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR); // гюдюмхе пефхлю тхкэрпюжхх (рхо рейярспш, оюпюлерпш тхкэрпю (слемэьючыхи/сбекхвхбючыхи), рхо тхкэрпю (NEAREST/LINEAR)
   //glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR); // рПХКХМЕИМЮЪ ТХКЭРПЮЖХЪ
    
    if (data) {
        GLenum format = GL_RGB; // оН СЛНКВЮМХЧ RGB
        if (channels == 4) {
            format = GL_RGBA; // еЯКХ ЙЮМЮКНБ 4, ХЯОНКЭГСЕЛ RGBA
        }
        else if (channels == 1) {
            format = GL_RED; // еЯКХ ЙЮМЮК НДХМ, ХЯОНКЭГСЕЛ RED (МЮОПХЛЕП, ДКЪ grayscale)
            
        }
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexImage2D(GL_TEXTURE_2D, 0, format, WinWidth, WinHeight, 0, format, GL_UNSIGNED_BYTE, data); // ябъгшбюмхе хгнапюфемхъ я рейярспни (мюгмювемхе рейярспш, спнбемэ дерюкхгюжхх, йнкхвеярбн жбернбшу йюмюкнб, ьхпхмю,
        // бшянрю, BORDER, тнплюр охйяекъ, рхо дюммшу охйяекъ, юдпея люяяхбю охйяекъ
        glGenerateMipmap(GL_TEXTURE_2D);
        stbi_image_free(data);
        data = nullptr; // CPU copy is no longer needed after the upload
    }
    else {
        std::cout << "нЬХАЙЮ ГЮЦПСГЙХ РЕЙЯРСПШ!" << std::endl;
    }
    return material.texture;
}
void baseClass::pose(const glm::vec3& position) { this->position = position; }
void baseClass::Positiontocorpus(glm::vec3 cor)
{
    return;
}
void baseClass::move(glm::vec3 amount) { position += amount; }
void baseClass::rotate(glm::vec3 amount)
{
    angle.x = normalizeAngle(angle.x + amount.x);
    angle.y = normalizeAngle(angle.y + amount.y);
    angle.z = normalizeAngle(angle.z + amount.z);
}

void baseClass::setAngle(glm::vec3 amount)
{
    angle = glm::vec3(normalizeAngle(amount.x), normalizeAngle(amount.y), normalizeAngle(amount.z));
}









void baseClass::update()
{
    model = glm::mat4(1.0f);

    model = glm::translate(model, position);

    model = glm::rotate(model, glm::radians(angle.x), glm::vec3(1.0f, 0.0f, 0.0f));
    model = glm::rotate(model, glm::radians(angle.y), glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::rotate(model, glm::radians(angle.z), glm::vec3(0.0f, 0.0f, 1.0f));
    scaleToWindow(koef);
    glActiveTexture(GL_TEXTURE0); // юйрхбюжхъ рейярспш
    //glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, material.texture); // брнпхвмне ябъгшбюмхе
    glUniformMatrix4fv(uModel, 1, GL_FALSE, &model[0][0]);

    glUniform3f(uSpecular, material.specular.x, material.specular.y, material.specular.z);
    glUniform1f(uShininess, material.shininess);
}

void baseClass::scaleToWindow(float a) {
    koef = a;
    model = glm::scale(model, glm::vec3(koef, koef, koef));
}

glm::mat4 baseClass::computeModelMatrix() const
{
    glm::mat4 m(1.0f);
    m = glm::translate(m, position);
    m = glm::rotate(m, glm::radians(angle.x), glm::vec3(1.0f, 0.0f, 0.0f));
    m = glm::rotate(m, glm::radians(angle.y), glm::vec3(0.0f, 1.0f, 0.0f));
    m = glm::rotate(m, glm::radians(angle.z), glm::vec3(0.0f, 0.0f, 1.0f));
    m = glm::scale(m, glm::vec3(koef));
    return m;
}

void baseClass::computeWorldBounds(glm::vec3& outMin, glm::vec3& outMax)
{
    if (!localBoundsReady)
    {
        if (points.empty())
        {
            localMin = localMax = glm::vec3(0.0f);
        }
        else
        {
            localMin = localMax = points[0];
            for (const glm::vec3& p : points)
            {
                localMin = glm::min(localMin, p);
                localMax = glm::max(localMax, p);
            }
        }
        localBoundsReady = true;
    }

    glm::mat4 m = computeModelMatrix();
    for (int i = 0; i < 8; ++i)
    {
        glm::vec3 corner(
            (i & 1) ? localMax.x : localMin.x,
            (i & 2) ? localMax.y : localMin.y,
            (i & 4) ? localMax.z : localMin.z);
        glm::vec3 w = glm::vec3(m * glm::vec4(corner, 1.0f));
        if (i == 0) { outMin = outMax = w; }
        else { outMin = glm::min(outMin, w); outMax = glm::max(outMax, w); }
    }
}

glm::vec3 baseClass::getAABBmin()
{
    glm::vec3 mn, mx;
    computeWorldBounds(mn, mx);
    return mn;
}

glm::vec3 baseClass::getAABBmax()
{
    glm::vec3 mn, mx;
    computeWorldBounds(mn, mx);
    return mx;
}