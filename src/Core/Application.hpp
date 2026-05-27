#pragma once

#include "Window.hpp"

class Application
{
public:
    Application();
    ~Application();

    void Run();

private:
    Window m_Window;

    uint32_t m_VAO;
    uint32_t m_VBO;
    uint32_t m_EBO;

    uint32_t m_Program;
};
