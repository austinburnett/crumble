#include <imgui/imgui.h>
#include <glad/glad.h>
#include <vector>

#include "grid.hpp"
#include "particle.hpp"
#include "particle_system.hpp"


extern Grid G_GRID;
extern const unsigned int COLUMNS;
extern const unsigned int ROWS;

int ParticleSystem::active_particle = ParticleType::SAND;
int ParticleSystem::s_particle_size = 0;

ParticleSystem::ParticleSystem(Window *const window) {
    G_WORKER_THREAD = std::thread(plot_particles_in_grid, window);
    colors_ = new glm::vec3[302500];
    translations_ = new glm::vec3[302500];
}

ParticleSystem::~ParticleSystem() {
    G_KEEP_THREAD_RUNNING = false;
    G_WORKER_THREAD.join();
}

void ParticleSystem::draw(unsigned int VAO, Shader& shader) {
    // Clear the previous frame's render.
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT); 

    glBindVertexArray(VAO);
    shader.use();

    int instance_count = 0;

    // Render all the particles to the framebuffer.
    for(int i = 0; i < ROWS; ++i) {
        for(int j = 0; j < COLUMNS; ++j) {
            if(G_GRID.at(i, j) != NULL && !G_GRID.at(i, j)->has_been_drawn) {
                glm::mat4 model(1.0f);
                G_GRID.at(i, j)->has_been_drawn = true;
                glm::vec3 color = G_GRID.at(i, j)->get_color();
                G_GRID.at(i, j)->update(i, j, G_GRID);

                glm::vec3 translation = grid_to_ndc(i, j, ROWS, COLUMNS);
                translations_[instance_count] = translation;
                colors_[instance_count] = color;
                ++instance_count;
            }
        }
    }
    gen_instanced_arrays_of_size(instance_count);

    if(instance_count > 0)
        glDrawArraysInstanced(GL_POINTS, 0, 1, instance_count);

    // Reset each particle's state so its only updated once per frame.
    G_GRID.reset_has_been_drawn_flags();

    glBindVertexArray(0);
}

void ParticleSystem::gen_instanced_arrays_of_size(int instance_count) {
    unsigned int instance_vbos[2];
    glGenBuffers(2, instance_vbos);

    // The translations instanced array.
    glBindBuffer(GL_ARRAY_BUFFER, instance_vbos[0]);
    glBufferData(GL_ARRAY_BUFFER, instance_count * sizeof(glm::vec3),
                 &translations_[0], GL_STATIC_DRAW);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glEnableVertexAttribArray(1);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glVertexAttribDivisor(1, 1);

    // The colors instanced array.
    glBindBuffer(GL_ARRAY_BUFFER, instance_vbos[1]);
    glBufferData(GL_ARRAY_BUFFER, instance_count * sizeof(glm::vec3),
                 &colors_[0], GL_STATIC_DRAW);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glEnableVertexAttribArray(2);
    glVertexAttribDivisor(2, 1);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void plot_particles_in_grid(Window* window) {
    static double xpos, ypos;

    while(G_KEEP_THREAD_RUNNING) {
        if(G_DO_WORK_IN_THREAD) {
            window->getCursorPos(&xpos, &ypos);
            int amount_to_plot;
            switch(ParticleSystem::s_particle_size) {
                case Size::SIZE_ZERO:
                    amount_to_plot = 1;  // 1x1
                    break;
                case Size::SIZE_ONE:
                    amount_to_plot = 4;  // 2x2
                    break;
                case Size::SIZE_TWO:
                    amount_to_plot = 16; // 4x4
                    break;
            }

            std::vector<Particle*> particles;
            //Particle* particles[amount_to_plot];
            switch(ParticleSystem::active_particle) {
                int i;
                case(ParticleType::WATER): {
                    for(i = 0; i < amount_to_plot; ++i)
                        particles.push_back(new WaterParticle());
                    break;
                }
                case(ParticleType::SAND): {
                    for(i = 0; i < amount_to_plot; ++i)
						particles.push_back(new SandParticle());
                    break;
                }
                case(ParticleType::WALL): {
                    for(i = 0; i < amount_to_plot; ++i)
					    particles.push_back(new WallParticle());
                    break;
                }
                case(ParticleType::SMOKE): {
                    for(i = 0; i < amount_to_plot; ++i)
					    particles.push_back(new SmokeParticle());
                    break;
                }
                case(ParticleType::WOOD): {
                    for(i = 0; i < amount_to_plot; ++i)
					    particles.push_back(new WoodParticle());
                    break;
                }
                case(ParticleType::FIRE): {
                    for(i = 0; i < amount_to_plot; ++i)
					    particles.push_back(new FireParticle());
                    break;
                }
                case(ParticleType::STEAM): {
                    for(i = 0; i < amount_to_plot; ++i)
					    particles.push_back(new SteamParticle());
                    break;
                }
            }

            int width, height;
            window->getSize(&width, &height);

            // Sync cursor to where the particles render at. The particles
            // will render offset from the cursor position without this.
            double x_over_width = xpos / width, y_over_height = ypos / height;
            int conversion_x = x_over_width * ROWS;
            int conversion_y = y_over_height * COLUMNS;

            // Flip the cursor's y-position such that it increases upwards.
            // This is necessary because I like working with coordinate systems
            // that have the origin in the bottom-left as opposed to the top-left.
            plot(Cell(conversion_x, int(COLUMNS-conversion_y)), amount_to_plot, particles);

            for(int i = 0; i < amount_to_plot; ++i)
                particles[i] = nullptr;
        }
    }
}

void plot(Cell cell, const int amount, std::vector<Particle*> &particles) {
    switch(amount) {
        case 1:
            plot_1x1(cell, particles[0]);
            break;
        case 4:
            plot_2x2(cell, particles);
            break;
        case 16:
            plot_4x4(cell, particles);
            break;
    }
}

void plot_1x1(Cell cell, Particle* &particle) {
    G_GRID.insert(cell, particle);
}

void plot_2x2(Cell cell, std::vector<Particle*> &particles) {
    G_GRID.insert(cell,              particles[0]);
    G_GRID.insert(cell.right(),      particles[1]);
    G_GRID.insert(cell.down(),       particles[2]);
    G_GRID.insert(cell.down_right(), particles[3]);
}

void plot_4x4(Cell cell, std::vector<Particle*> &particles) {
    // Top row
    G_GRID.insert(cell,               particles[0]);
    G_GRID.insert(cell.x + 1, cell.y, particles[1]);
    G_GRID.insert(cell.x + 2, cell.y, particles[2]);
    G_GRID.insert(cell.x + 3, cell.y, particles[3]);

    // Middle rows
    G_GRID.insert(cell.x,     cell.y - 1, particles[4]);
    G_GRID.insert(cell.x + 1, cell.y - 1, particles[5]);
    G_GRID.insert(cell.x + 2, cell.y - 1, particles[6]);
    G_GRID.insert(cell.x + 3, cell.y - 1, particles[7]);

    G_GRID.insert(cell.x,     cell.y - 2, particles[8]);
    G_GRID.insert(cell.x + 1, cell.y - 2, particles[9]);
    G_GRID.insert(cell.x + 2, cell.y - 2, particles[10]);
    G_GRID.insert(cell.x + 3, cell.y - 2, particles[11]);

    // Bottom row
    G_GRID.insert(cell.x,     cell.y - 3, particles[12]);
    G_GRID.insert(cell.x + 1, cell.y - 3, particles[13]);
    G_GRID.insert(cell.x + 2, cell.y - 3, particles[14]);
    G_GRID.insert(cell.x + 3, cell.y - 3, particles[15]);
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
