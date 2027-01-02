#include <glad/glad.h>

#include "grid.hpp"
#include "particleMgr.hpp"
#include "renderer.hpp"

extern Grid G_GRID;


void Renderer::draw(unsigned int VAO, Shader& shader)
{
    glm::vec3* aColors         = new glm::vec3[GRID_NUM_ELEMENTS];
    glm::vec3* aTranslations   = new glm::vec3[GRID_NUM_ELEMENTS];

    // Clear the previous frame's render.
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT); 

    glBindVertexArray(VAO);
    shader.use();

    int instance_count = 0;

    for(int i = 0; i < GRID_ROWS; ++i)
    {
        for(int j = 0; j < GRID_COLUMNS; ++j)
        {
            if(G_GRID.at(i, j) != NULL && !G_GRID.at(i, j)->has_been_drawn)
            {
                glm::mat4 model(1.0f);
                G_GRID.at(i, j)->has_been_drawn = true;
                glm::vec3 color = G_GRID.at(i, j)->get_color();
                G_GRID.at(i, j)->update(i, j, G_GRID);

                glm::vec3 translation = grid_to_ndc(i, j, GRID_ROWS, GRID_COLUMNS);
                aTranslations[instance_count] = translation;
                aColors[instance_count] = color;
                ++instance_count;
            }
        }
    }
    
    gen_instanced_arrays_of_size(aTranslations, aColors, instance_count);

    if(instance_count > 0)
    {
        glDrawArraysInstanced(GL_POINTS, 0, 1, instance_count);
    }

    // Reset each particle's state so its only updated once per frame.
    G_GRID.reset_has_been_drawn_flags();

    glBindVertexArray(0);

    delete[] aColors;
    delete[] aTranslations;
}

void Renderer::gen_instanced_arrays_of_size(glm::vec3* aTranslations, glm::vec3* aColors, int instance_count)
{
    unsigned int instance_vbos[2];
    glGenBuffers(2, instance_vbos);

    // The translations instanced array.
    glBindBuffer(GL_ARRAY_BUFFER, instance_vbos[0]);
    glBufferData(GL_ARRAY_BUFFER, instance_count * sizeof(glm::vec3),
                 &aTranslations[0], GL_STATIC_DRAW);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glEnableVertexAttribArray(1);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glVertexAttribDivisor(1, 1);

    // The colors instanced array.
    glBindBuffer(GL_ARRAY_BUFFER, instance_vbos[1]);
    glBufferData(GL_ARRAY_BUFFER, instance_count * sizeof(glm::vec3),
                 &aColors[0], GL_STATIC_DRAW);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glEnableVertexAttribArray(2);
    glVertexAttribDivisor(2, 1);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

Point::Point() {
    float vertices[] = {
         0.0f, 0.0f, 1.0f
    };

    glPointSize(2);

    glGenBuffers(1, &VBO);
    glGenVertexArrays(1, &VAO);

    // Set the newly generated objects as objects currently in use.
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    // Create a new data store for the current buffer object.
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Unbind the VAO.
    glBindVertexArray(0);

    // The vertex buffer object can be deleted after the VAO is unbound
    // since the VAO will maintain a reference to the VBO.
    glDeleteBuffers(1, &VBO);
}

Point::~Point() {
    glDeleteVertexArrays(1, &VAO);
}
