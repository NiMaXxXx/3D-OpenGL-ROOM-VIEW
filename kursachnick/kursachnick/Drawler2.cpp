#include "drawler.h"


Drawer::Drawer(GLFWwindow* window)
{
    this->window = window;
    glClearColor(0.5f, 0.5f, 0.5f, 1.0f);
}

void Drawer::render(std::vector<baseClass*>& bodies)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    for (baseClass* Figura : bodies)
    {
        for (int i = 0; i < Figura->getIndexes().size(); i++) {
            glGenVertexArrays(1, &vao);
            glBindVertexArray(vao);

            glGenBuffers(1, &points_vbo);
            glBindBuffer(GL_ARRAY_BUFFER, points_vbo);
            glBufferData(GL_ARRAY_BUFFER, Figura->getPoints().size() * sizeof(glm::vec3), &Figura->getPoints()[0], GL_STATIC_DRAW);
            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, NULL);
            glEnableVertexAttribArray(0);

            glGenBuffers(1, &normals_vbo);
            glBindBuffer(GL_ARRAY_BUFFER, normals_vbo);
            glBufferData(GL_ARRAY_BUFFER, Figura->getNormals().size() * sizeof(glm::vec3), &Figura->getNormals()[0], GL_STATIC_DRAW);
            glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, NULL);
            glEnableVertexAttribArray(1);


            // ÏÎÌÅÙÅÍÈÅ ÊÎÎÐÄÈÍÀÒ Â ÏÀÌßÒÜ 
            glGenBuffers(1, &tex_vbo);
            glBindBuffer(GL_ARRAY_BUFFER, tex_vbo);
            glBufferData(GL_ARRAY_BUFFER, Figura->getTextures().size() * sizeof(glm::vec2), &Figura->getTextures()[0], GL_STATIC_DRAW);
            glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 0, NULL);
            glEnableVertexAttribArray(2);
            GLuint ebo;
            glGenBuffers(1, &ebo);
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
            glBufferData(GL_ELEMENT_ARRAY_BUFFER, Figura->getIndexes()[i].size() * sizeof(unsigned int), &Figura->getIndexes()[i][0], GL_STATIC_DRAW);


            Figura->update();

            glEnable(GL_BLEND);
            glEnable(GL_DEPTH_TEST);
            glDepthFunc(GL_LESS);
            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

            glDrawElements(GL_TRIANGLES, Figura->getIndexes()[i].size(), GL_UNSIGNED_INT, 0);
            //glDrawArrays(GL_TRIANGLES, 0, Figura->getPoints().size());

            glDeleteBuffers(1, &points_vbo);
            glDeleteBuffers(1, &normals_vbo);
            glDeleteBuffers(1, &ebo);
            glDeleteBuffers(1, &tex_vbo);
            glDeleteVertexArrays(1, &vao);
        }

    }

    glfwPollEvents();
    glfwSwapBuffers(window);
}
