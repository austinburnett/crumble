#ifndef PARTICLE_SYSTEM_H
#define PARTICLE_SYSTEM_H

#include <thread>
#include <vector>

#include <glm/glm.hpp>
#include <glm/ext/matrix_transform.hpp>

#include <imgui/imgui.h>
#include <imgui/backends/imgui_impl_glfw.h>
#include <imgui/backends/imgui_impl_opengl3.h>

#include "grid.hpp"
#include "shader.hpp"
#include "window.hpp"

inline bool        G_KEEP_THREAD_RUNNING = true;
inline bool        G_DO_WORK_IN_THREAD = false;
inline std::thread G_WORKER_THREAD;


class ParticleSystem
{
public:
    ParticleSystem(Window *const window);
    ~ParticleSystem();

    void draw(const unsigned int VAO, Shader& shader);

    static int active_particle;
    static int s_particle_size;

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


// Utility Functions
//==============================================================================

namespace Size {
    enum: int {
        SIZE_ZERO = 0,
        SIZE_ONE  = 1,
        SIZE_TWO  = 2
    };
};

// This plots particles in the grid corresponding to the cursor's location
// which are in screen coordinates [0, 0], is in the top-left whereas the
// position [0, 0] in the grid corresponds to the bottom-left corner.
void plot_particles_in_grid(Window* window);

void plot(Cell cell, const int amount, std::vector<Particle*> &particles);
void plot_1x1(Cell cell, Particle* &particle);
void plot_2x2(Cell cell, std::vector<Particle*> &particles);
void plot_4x4(Cell cell, std::vector<Particle*> &particles);


// Drawing
//==============================================================================

struct Point
{
public:
    Point();
    ~Point();

    unsigned int VBO, VAO;
};
#endif // ifndef PARTICLE_SYSTEM_H
