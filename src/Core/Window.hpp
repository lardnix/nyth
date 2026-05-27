#pragma once

#define GLFW_INCLUDE_NONE
#include "GLFW/glfw3.h"

#include <cstdint>
#include <string>
#include <vector>

typedef void (*WindowResizeCallback)(uint32_t width, uint32_t height);

class Window
{
public:
    Window(const std::string& title, uint32_t width, uint32_t height);
    ~Window();

    bool ShouldClose() const;

    void SwapBuffers() const;
    void PollEvents() const;

    GLFWwindow* GetHandle() const;

    void OnResize(WindowResizeCallback callback);

private:
    static void ErrorCallback(int error, const char* description);
    static void ResizeCallback(GLFWwindow* window, int width, int height);
    static void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);

private:
    GLFWwindow* m_Handle;

    static uint32_t s_Width;
    static uint32_t s_Height;

    static std::vector<WindowResizeCallback> s_ResizeCallbacks;
};
