#include "renderer.hpp"
#include "particleMgr.hpp"
#include "time.hpp"
#include "window.hpp"


int main()
{
    Window window(1000, 1000, "Crumble");
    Renderer renderer(&window);
    ParticleMgr particleMgr(&window);

    // TODO: Don't hardcode this path.
    // Setup the graphics pipeline with the corresonding fragment and vertex shader.
    Shader ourShader("C:\\Users\\aburn\\repos\\crumble\\src\\shaders\\shader.vs", "C:\\Users\\aburn\\repos\\crumble\\src\\shaders\\shader.fs");
    Point point;

    // The render loop.
    while ( !window.should_close() )
    {
        int64_t startingTime_ticks = getMonotonicTime_ticks();
        window.beginFrame();

        renderer.draw(point.VAO, ourShader);

        int64_t endingTime_ticks = getMonotonicTime_ticks();

        window.display_particle_options_menu(endingTime_ticks - startingTime_ticks);
        window.endFrame();
    }

    return (EXIT_SUCCESS);
}
