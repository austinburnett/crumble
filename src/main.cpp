#include <glad/glad.h>

#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/ext/matrix_transform.hpp>

#include "particle_system.hpp"
#include "window.hpp"
#include "imgui_wrapper.hpp"
#include "gl_objects.hpp"
#include "timer.hpp"

inline Grid GRID;

int main() {
    Window window(1000, 1000, "Crumble");
    window.set_callbacks();
    ImguiWrapper imgui(window.get_window());
    ParticleSystem particle_system(window.get_window());
    Timer frame_timer;

    // TODO: Don't hardcode this path.
    // Setup the graphics pipeline with the corresonding fragment and vertex shader.
    Shader ourShader("C:\\Users\\aburn\\repos\\crumble\\src\\shaders\\shader.vs", "C:\\Users\\aburn\\repos\\crumble\\src\\shaders\\shader.fs");
    Point point;

    // The render loop.
    while (!glfwWindowShouldClose(window.get_window())) {
        imgui.render_loop_iteration();

        //ImGui::ShowDemoWindow();
        display_particle_options_menu(frame_timer.get_prev_elapsed_time().count());

        particle_system.process_input(window.get_window());
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT); 

        particle_system.draw(point.VAO, ourShader);

        window.poll_events();

        frame_timer.stop();
        imgui.render();
        window.swap_buffers();
        frame_timer.start();
    }

    return (EXIT_SUCCESS);
}
