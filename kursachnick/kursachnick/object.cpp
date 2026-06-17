#include "object.h"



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
    
    glGenTextures(1, &material.texture); // ГЕНЕРАЦИЯ УНИКАЛЬНОГО ИМЕНИ ТЕКСТУРЫ (КОЛИЧЕСТВО ИДЕНТИФИКАТОРОВ И МАССИВ)
    glBindTexture(GL_TEXTURE_2D, material.texture); // ПЕРВИЧНОЕ СВЯЗЫВАНИЕ (ЦЕЛЕВОЙ ОБЪЕКТ И ИДЕНТИФИКАТОР ТЕКСТУРЫ)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT); // УСТАНОВКА РЕЖИМА МОЗАИЧНОГО НАЛОЖЕНИЯ (ВТОРОЙ ПАРАМЕТР - ОСЬ ТЕКСТУРНЫХ КООРДИНАТ, ТРЕТИЙ ПАРАМЕТР - ТРЕБУЕМЫЙ РЕЖИМ)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR); // ЗАДАНИЕ РЕЖИМА ФИЛЬТРАЦИИ (ТИП ТЕКСТУРЫ, ПАРАМЕТРЫ ФИЛЬТРА (УМЕНЬШАЮЩИЙ/УВЕЛИЧИВАЮЩИЙ), ТИП ФИЛЬТРА (NEAREST/LINEAR)
   //glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR); // Трилинейная фильтрация
    
    if (data) {
        GLenum format = GL_RGB; // По умолчанию RGB
        if (channels == 4) {
            format = GL_RGBA; // Если каналов 4, используем RGBA
        }
        else if (channels == 1) {
            format = GL_RED; // Если канал один, используем RED (например, для grayscale)
            
        }
        cout << channels << endl;
        glTexImage2D(GL_TEXTURE_2D, 0, format, WinWidth, WinHeight, 0, format, GL_UNSIGNED_BYTE, data); // СВЯЗЫВАНИЕ ИЗОБРАЖЕНИЯ С ТЕКСТУРОЙ (НАЗНАЧЕНИЕ ТЕКСТУРЫ, УРОВЕНЬ ДЕТАЛИЗАЦИИ, КОЛИЧЕСТВО ЦВЕТОВЫХ КАНАЛОВ, ШИРИНА,
        // ВЫСОТА, BORDER, ФОРМАТ ПИКСЕЛЯ, ТИП ДАННЫХ ПИКСЕЛЯ, АДРЕС МАССИВА ПИКСЕЛЯ
        glGenerateMipmap(GL_TEXTURE_2D); // УСТАНОВКА РЕЖИМА МИПМАП НАЛОЖЕНИЯ (ТИП ТЕКСТУРЫ)
    }
    else {
        std::cout << "Ошибка загрузки текстуры!" << std::endl;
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
    // Ограничение вращения до 180 градусов по каждой оси
    if (angle.x + amount.x > 180.0f)
    {
        angle.x = 360.0f;  // Устанавливаем предел
    }

    else
    {
        angle.x += amount.x;
    }

    if (angle.y + amount.y > 180.0f)
    {
        angle.y = 360.0f;  // Устанавливаем предел
    }
    else
    {
        angle.y += amount.y;
    }

    if (angle.z + amount.z > 180.0f)
    {
        angle.z = 160.0f;  // Устанавливаем предел
    }
    else
    {
        angle.z += amount.z;
    }
}

void baseClass::setAngle(glm::vec3 amount)
{
    angle.y = amount.y;

}





void baseClass::update()
{
    model = glm::mat4(1.0f);

    model = glm::translate(model, position);

    model = glm::rotate(model, glm::radians(angle.x), glm::vec3(1.0f, 0.0f, 0.0f));
    model = glm::rotate(model, glm::radians(angle.y), glm::vec3(0.0f, 1.0f, 0.0f));
    scaleToWindow(koef);
    glActiveTexture(GL_TEXTURE0); // АКТИВАЦИЯ ТЕКСТУРЫ
    //glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, material.texture); // ВТОРИЧНОЕ СВЯЗЫВАНИЕ
    glUniformMatrix4fv(uModel, 1, GL_FALSE, &model[0][0]);
    glUniform1f(uTexture, material.texture);
    glUniform3f(uSpecular, material.specular.x, material.specular.y, material.specular.z);
    glUniform1f(uShininess, material.shininess);
}

void baseClass::scaleToWindow(float a) {
    koef = a;
    model = glm::scale(model, glm::vec3(koef, koef, koef));
}

glm::vec3 baseClass::getAABBmin() {
    return position + sdvig - size * 0.5f; // glm::vec3(-3.f, 2.f, 1.f)
}

glm::vec3 baseClass::getAABBmax() {
    return position + sdvig + size * 0.5f;
}