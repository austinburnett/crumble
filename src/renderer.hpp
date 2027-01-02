#pragma once

#include "shader.hpp"


class Renderer
{
public:
    void draw(const unsigned int VAO, Shader& shader);

private:
    // Creates multiple instanced arrays with the size specified.
    void gen_instanced_arrays_of_size(glm::vec3* aTranslations, glm::vec3* aColors, int instance_count);
};


// Drawing
//==============================================================================

struct Point
{
public:
    Point();
    ~Point();

    unsigned int VBO, VAO;
};
