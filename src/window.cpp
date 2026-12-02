#include <csignal>
#include <iostream>
#include <thread>

#include <glad/glad.h>
#include <imgui/backends/imgui_impl_glfw.h>
#include <imgui/backends/imgui_impl_opengl3.h>
#include <imgui/imgui.h>

#include "window.hpp"

extern std::thread G_WORKER_THREAD;
extern bool        G_DO_WORK_IN_THREAD;
extern bool        G_KEEP_THREAD_RUNNING;

Window::Window(const int width, const int height, const char* title)
{
    // Glfw Setup.
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    // GlfW window and openGl context creation.
    m_window = glfwCreateWindow(width, height, title, NULL, NULL);

    if (m_window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        raise(-1);
    }
    glfwMakeContextCurrent(m_window);
    glfwSetInputMode(m_window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);

    // Load the OpenGL function pointers with glad.
    if ( !gladLoadGLLoader((GLADloadproc)glfwGetProcAddress) )
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        raise(-1);
    }

    this->set_callbacks();

    // ImGui Setup.
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO imgui_io = ImGui::GetIO();
    imgui_io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    ImGui_ImplGlfw_InitForOpenGL(m_window, true);
    ImGui_ImplOpenGL3_Init();
}

Window::~Window(void)
{
    // ImGui Teardown.
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    // Glfw Teardown.
    glfwDestroyWindow(m_window);
    glfwTerminate();
}

GLFWwindow* Window::get_window(void)
{
    return m_window;
}

void Window::beginFrame(void)
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();

    // TODO: Check to see if this comment is accurate.
    // Calls to ImGui must be made after ImGui::NewFrame().
    ImGui::NewFrame();
}

void Window::endFrame(void)
{
    glfwPollEvents();

    if ( glfwGetKey(m_window, GLFW_KEY_ESCAPE) == GLFW_PRESS )
    {
        glfwSetWindowShouldClose(m_window, true);
    }

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    glfwSwapBuffers(m_window);
}

void Window::set_callbacks(void)
{
    glfwSetErrorCallback([](int error, const char* description) {
        std::cout << "Error: " << error << '\n' << description << '\n';
    });
    glfwSetFramebufferSizeCallback(m_window, [](GLFWwindow* window, int width, int height) {
        glViewport(0, 0, width, height);
    });
    glfwSetMouseButtonCallback(m_window, [](GLFWwindow* window, int button, int action, int mods) {
        if(button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS)
        {
            G_DO_WORK_IN_THREAD = true;
        }
        else if(button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE)
        {
            G_DO_WORK_IN_THREAD = false;
        }
    });
}

int Window::should_close(void)
{
    return glfwWindowShouldClose(m_window);
}
