#pragma once

#include <GLFW/glfw3.h>


// Initialize this class before using OpenGl functions.
class Window
{
public:
    Window(const int width, const int height, const char* title);
    ~Window(void);

    Window(const Window&) = delete;
    Window(Window&&)      = delete;

    Window&     operator=(const Window&) = delete;
    Window&     operator=(Window&&)      = delete;

    void        getCursorPos(double* x, double* y);
    void        getSize(int* width, int* height);

    void        beginFrame(void);
    void        endFrame(void);
    int         should_close(void);

    // Displays a menu consisting of different particles types to render.
    void        display_particle_options_menu(int64_t frameTime_ticks);

private:
    void        set_callbacks();

    GLFWwindow* m_window = NULL;
};

