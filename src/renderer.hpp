#pragma once

#include "shader.hpp"
#include "window.hpp"


class Renderer
{
public:
    Renderer(Window *const window);

    void draw(const unsigned int VAO, Shader& shader);

private:
    // Creates multiple instanced arrays with the size specified.
    void gen_instanced_arrays_of_size(int instance_count);

    // The size of this array is the max particle limit for the grid size
    // 550 x 550. This buffer stores the translations for each particle.
    // WARNING! The stack size varies depending on the OS.
    //glm::vec3 translations_[22500];
    //glm::vec3 colors_[22500];

    // Allocate a fuckkkk ton
    glm::vec3* translations_;
    glm::vec3* colors_;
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
