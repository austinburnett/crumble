#include <csignal>
#include <iostream>
#include <thread>

#include <glad/glad.h>
#include <imgui/backends/imgui_impl_glfw.h>
#include <imgui/backends/imgui_impl_opengl3.h>
#include <imgui/imgui.h>

// TODO: All of these particle includes are because of display_particle_options_menu().
#include "particle.hpp"
#include "particle_sizes.hpp"
#include "particle_system.hpp"
#include "particle_types.hpp"
#include "time.hpp"
#include "window.hpp"

extern std::thread G_WORKER_THREAD;
extern bool        G_DO_WORK_IN_THREAD;
extern bool        G_KEEP_THREAD_RUNNING;
extern Grid        G_GRID;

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


// Particle Options Menu
//==============================================================================

void Window::display_particle_options_menu(int64_t frameTime_ticks)
{
    ImGuiWindowFlags imgui_window_flags = 0;
    bool* p_open = NULL;
    imgui_window_flags |= ImGuiWindowFlags_NoMove;

    ImGuiIO& io = ImGui::GetIO();

    ImGui::Begin("Particle Choices", p_open, imgui_window_flags);

    // TODO: Investigate why strange artifacts appear when trying to print
    // uint64_t instead. Remove the cast from uint64_t to float.
    ImGui::Text("Frame time: %f mSec", (float)mSecFromTicks(frameTime_ticks));

    if(ImGui::IsMousePosValid())
        ImGui::Text("Mouse pos: (%g, %g)", io.MousePos.x, io.MousePos.y);
    else
        ImGui::Text("Mouse pos: <Invalid>");
    ImGui::Text("Mouse delta: (%g, %g)", io.MouseDelta.x, io.MouseDelta.y);

    ImGui::RadioButton("Size 0", &ParticleSystem::s_particle_size, Size::SIZE_ZERO);
    ImGui::RadioButton("Size 1", &ParticleSystem::s_particle_size, Size::SIZE_ONE);
    ImGui::RadioButton("Size 2", &ParticleSystem::s_particle_size, Size::SIZE_TWO);
    ImGui::NewLine();
    
    ImGui::RadioButton(SandParticle::name.c_str(),
                       &ParticleSystem::active_particle,
                       ParticleType::SAND);
    ImGui::RadioButton(WaterParticle::name.c_str(),
                       &ParticleSystem::active_particle,
                       ParticleType::WATER);
    ImGui::RadioButton(WallParticle::name.c_str(),
                       &ParticleSystem::active_particle,
                       ParticleType::WALL);
    ImGui::RadioButton(SmokeParticle::name.c_str(),
                       &ParticleSystem::active_particle,
                       ParticleType::SMOKE);
    ImGui::RadioButton(WoodParticle::name.c_str(),
                       &ParticleSystem::active_particle,
                       ParticleType::WOOD);
    ImGui::RadioButton(FireParticle::name.c_str(),
                       &ParticleSystem::active_particle,
                       ParticleType::FIRE);
    ImGui::RadioButton(SteamParticle::name.c_str(),
                       &ParticleSystem::active_particle,
                       ParticleType::STEAM);
    ImGui::NewLine();
    if(ImGui::Button("Clear"))
        G_GRID.clear();

    ImGui::End();
}

void Window::getCursorPos(double* x, double* y)
{
    glfwGetCursorPos(m_window, x, y);
}

void Window::getSize(int* width, int* height)
{
    glfwGetWindowSize(m_window, width, height);
}
