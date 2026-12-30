#pragma once

#include <GLFW/glfw3.h>


// This class must be constructed before calling any openGl functions
// since it loads the openGl function pointers.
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

    bool        shouldClose(void);

    void        displayParticleOptionsMenu(int64_t frameTime_ticks);

private:
    void        setCallbacks();

    GLFWwindow* m_window = NULL;
};

