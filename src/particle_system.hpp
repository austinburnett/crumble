#ifndef PARTICLE_SYSTEM_H
#define PARTICLE_SYSTEM_H

#include <thread>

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


// State Management
//==============================================================================

namespace Size {
    enum: int {
        SIZE_ZERO = 0,  // 1x1
        SIZE_ONE  = 1,  // 2x2
        SIZE_TWO  = 2,  // 4x4
    };
};

// This plots particles in the grid corresponding to the cursor's location
// which are in screen coordinates [0, 0], is in the top-left whereas the
// position [0, 0] in the grid corresponds to the bottom-left corner.
void plot_particles_in_grid(Window* window);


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
