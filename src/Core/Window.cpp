#include "Window.hpp"

#ifdef NYTH_UTILS
#include "../Utils/Screenshot.hpp"
#endif

#include <glad/gl.h>

#include <cassert>
#include <print>

uint32_t Window::s_Width;
uint32_t Window::s_Height;

std::vector<WindowResizeCallback> Window::s_ResizeCallbacks;

// TODO: Once Log System is implemented, update this error callback to use log instead
void Window::ErrorCallback(int error, const char* description)
{
    std::println("[ERROR][GLFW][{}]: {}", error, description);
}

void Window::ResizeCallback(GLFWwindow* window, int width, int height)
{
    s_Width  = static_cast<uint32_t>(width);
    s_Height = static_cast<uint32_t>(height);

    for (auto& callback : s_ResizeCallbacks)
        callback(s_Width, s_Height);
}

void Window::KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
#ifdef NYTH_UTILS
    if (key == GLFW_KEY_F1 && action == GLFW_PRESS)
        Utils::Screenshot::Capture(s_Width, s_Height);
#endif
}

Window::Window(const std::string& title, uint32_t width, uint32_t height)
{
    glfwSetErrorCallback(ErrorCallback);

    assert(glfwInit());

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);
    glfwWindowHint(GLFW_MAXIMIZED, GLFW_TRUE);

    m_Handle = glfwCreateWindow(1280, 720, "Nyth", nullptr, nullptr);
    assert(m_Handle != nullptr);

    glfwMakeContextCurrent(m_Handle);
    glfwSwapInterval(0);

    gladLoadGL(glfwGetProcAddress);

    glfwSetWindowSizeCallback(m_Handle, ResizeCallback);
    glfwSetKeyCallback(m_Handle, KeyCallback);
}

Window::~Window()
{
    glfwDestroyWindow(m_Handle);
    glfwTerminate();
}

bool Window::ShouldClose() const
{
    return glfwWindowShouldClose(m_Handle);
}

void Window::SwapBuffers() const
{
    glfwSwapBuffers(m_Handle);
}

void Window::PollEvents() const
{
    glfwPollEvents();
}

GLFWwindow* Window::GetHandle() const
{
    return m_Handle;
}

void Window::OnResize(WindowResizeCallback callback)
{
    s_ResizeCallbacks.push_back(callback);
}
