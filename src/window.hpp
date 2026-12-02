#pragma once

#include <GLFW/glfw3.h>


// Handles the initial setup of GLFW.
// It is not meant to replace all of GLFW.
class Window {
public:
    Window(const int width, const int height, const char* title);
    ~Window();
    Window(const Window&)            = delete;
    Window& operator=(const Window&) = delete;
    Window(Window&&)                 = delete;
    Window& operator=(Window&&)      = delete;

    GLFWwindow* get_window();
    void set_callbacks();

    void poll_events() {
        glfwPollEvents();
    }
    void swap_buffers() {
        glfwSwapBuffers(m_window);
    }

private:
    GLFWwindow* m_window = NULL;
};
