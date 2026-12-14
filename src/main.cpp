#include "particle_system.hpp"
#include "window.hpp"
#include "time.hpp"

inline Grid G_GRID;

int main()
{
    Window window(1000, 1000, "Crumble");
    ParticleSystem particle_system(&window);

    // TODO: Don't hardcode this path.
    // Setup the graphics pipeline with the corresonding fragment and vertex shader.
    Shader ourShader("C:\\Users\\aburn\\repos\\crumble\\src\\shaders\\shader.vs", "C:\\Users\\aburn\\repos\\crumble\\src\\shaders\\shader.fs");
    Point point;

    // The render loop.
    while ( !window.should_close() )
    {
        int64_t startingTime_ticks = getMonotonicTime_ticks();
        window.beginFrame();

        particle_system.draw(point.VAO, ourShader);

        int64_t endingTime_ticks = getMonotonicTime_ticks();

        window.display_particle_options_menu(endingTime_ticks - startingTime_ticks);
        window.endFrame();
    }

    return (EXIT_SUCCESS);
}
