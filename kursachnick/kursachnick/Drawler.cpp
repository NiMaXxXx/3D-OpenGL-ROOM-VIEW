#include "drawler.h"


namespace
{
    // Build VAO/VBO once per object/material group.
    void buildObjectBuffers(baseClass* obj)
    {
        const auto& groups = obj->getIndexes();
        const auto& points = obj->getPoints();
        const auto& normals = obj->getNormals();
        const auto& texcoords = obj->getTextures();

        obj->meshBuffers.clear();
        obj->meshBuffers.resize(groups.size());

        for (size_t g = 0; g < groups.size(); ++g)
        {
            baseClass::MeshBuffers& m = obj->meshBuffers[g];
            m.indexCount = static_cast<GLsizei>(groups[g].size());

            if (m.indexCount == 0 || points.empty())
                continue;

            glGenVertexArrays(1, &m.vao);
            glBindVertexArray(m.vao);

            glGenBuffers(1, &m.points_vbo);
            glBindBuffer(GL_ARRAY_BUFFER, m.points_vbo);
            glBufferData(GL_ARRAY_BUFFER, points.size() * sizeof(glm::vec3), points.data(), GL_STATIC_DRAW);
            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, nullptr);
            glEnableVertexAttribArray(0);

            glGenBuffers(1, &m.normals_vbo);
            glBindBuffer(GL_ARRAY_BUFFER, m.normals_vbo);
            glBufferData(GL_ARRAY_BUFFER, normals.size() * sizeof(glm::vec3), normals.data(), GL_STATIC_DRAW);
            glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, nullptr);
            glEnableVertexAttribArray(1);

            glGenBuffers(1, &m.tex_vbo);
            glBindBuffer(GL_ARRAY_BUFFER, m.tex_vbo);
            glBufferData(GL_ARRAY_BUFFER, texcoords.size() * sizeof(glm::vec2), texcoords.data(), GL_STATIC_DRAW);
            glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 0, nullptr);
            glEnableVertexAttribArray(2);

            glGenBuffers(1, &m.ebo);
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m.ebo);
            glBufferData(GL_ELEMENT_ARRAY_BUFFER, groups[g].size() * sizeof(unsigned int), groups[g].data(), GL_STATIC_DRAW);
        }

        glBindVertexArray(0);
        obj->gpuBuilt = true;
    }
}


Drawer::Drawer(GLFWwindow* window)
{
    this->window = window;
    glClearColor(0.5f, 0.5f, 0.5f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
}

void Drawer::render(std::vector<baseClass*>& bodies)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    for (baseClass* obj : bodies)
    {
        if (!obj->gpuBuilt)
            buildObjectBuffers(obj);

        obj->update();

        for (const baseClass::MeshBuffers& m : obj->meshBuffers)
        {
            if (m.vao == 0 || m.indexCount == 0)
                continue;

            glBindVertexArray(m.vao);
            glDrawElements(GL_TRIANGLES, m.indexCount, GL_UNSIGNED_INT, 0);
        }
    }

    glBindVertexArray(0);
    glfwPollEvents();
    glfwSwapBuffers(window);
}
