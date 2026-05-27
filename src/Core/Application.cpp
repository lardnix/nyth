#include "Application.hpp"

#include <glad/gl.h>

static void UpdateViewport(uint32_t width, uint32_t height)
{
    glViewport(0, 0, width, height);
}

Application::Application() : m_Window("Nyth", 1280, 720)
{
    m_Window.OnResize(UpdateViewport);

    glCreateVertexArrays(1, &m_VAO);

    glEnableVertexArrayAttrib(m_VAO, 0);
    glVertexArrayAttribFormat(m_VAO, 0, 3, GL_FLOAT, GL_FALSE, 0);
    glVertexArrayAttribBinding(m_VAO, 0, 0);

    float vertices[] = {0.0f, 0.5f, 0.0f, -0.5f, -0.5f, 0.0f, 0.5f, -0.5f, 0.0f};

    glCreateBuffers(1, &m_VBO);
    glNamedBufferData(m_VBO, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexArrayVertexBuffer(m_VAO, 0, m_VBO, 0, 3 * sizeof(float));

    uint32_t indices[] = {0, 1, 2};

    glCreateBuffers(1, &m_EBO);
    glNamedBufferData(m_EBO, sizeof(indices), indices, GL_STATIC_DRAW);
    glVertexArrayElementBuffer(m_VAO, m_EBO);

    const char* vertexSource = "#version 460 core\n"
                               "layout (location = 0) in vec3 aPosition;\n"
                               "void main()\n"
                               "{\n"
                               "    gl_Position = vec4(aPosition, 1.0f);"
                               "}\n";

    uint32_t vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexSource, nullptr);
    glCompileShader(vertexShader);

    const char* fragmentSource = "#version 460 core\n"
                                 "out vec4 FragColor;\n"
                                 "void main()\n"
                                 "{\n"
                                 "    FragColor = vec4(1.0f);"
                                 "}\n";

    uint32_t fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentSource, nullptr);
    glCompileShader(fragmentShader);

    m_Program = glCreateProgram();

    glAttachShader(m_Program, vertexShader);
    glAttachShader(m_Program, fragmentShader);
    glLinkProgram(m_Program);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

Application::~Application()
{
    glDeleteProgram(m_Program);

    glDeleteBuffers(1, &m_EBO);
    glDeleteBuffers(1, &m_VBO);
    glDeleteVertexArrays(1, &m_VAO);
}

void Application::Run()
{
    while (!m_Window.ShouldClose())
    {
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(m_Program);
        glBindVertexArray(m_VAO);

        glDrawElements(GL_TRIANGLES, 3, GL_UNSIGNED_INT, 0);

        glBindVertexArray(0);
        glUseProgram(0);

        m_Window.SwapBuffers();
        m_Window.PollEvents();
    }
}
