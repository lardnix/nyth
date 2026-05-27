#include "Core/Window.hpp"

#include <GLFW/glfw3.h>

#include <glad/gl.h>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb/stb_image_write.h>

void SaveScreenshot()
{
    std::vector<unsigned char> pixels(1920 * 1080 * 3);
    glReadPixels(0, 0, 1920, 1080, GL_RGB, GL_UNSIGNED_BYTE, pixels.data());

    stbi_flip_vertically_on_write(true);
    stbi_write_png("render.png", 1920, 1080, 3, pixels.data(), 1920 * 3);
}

void UpdateViewport(uint32_t width, uint32_t height)
{
    glViewport(0, 0, width, height);
}

int main()
{
    Window window("Nyth", 1280, 720);

    window.OnResize(UpdateViewport);

    uint32_t vao;
    glCreateVertexArrays(1, &vao);

    glEnableVertexArrayAttrib(vao, 0);
    glVertexArrayAttribFormat(vao, 0, 3, GL_FLOAT, GL_FALSE, 0);
    glVertexArrayAttribBinding(vao, 0, 0);

    uint32_t vbo;
    float vertices[] = {0.0f, 0.5f, 0.0f, -0.5f, -0.5f, 0.0f, 0.5f, -0.5f, 0.0f};

    glCreateBuffers(1, &vbo);
    glNamedBufferData(vbo, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexArrayVertexBuffer(vao, 0, vbo, 0, 3 * sizeof(float));

    uint32_t ebo;
    uint32_t indices[] = {0, 1, 2};

    glCreateBuffers(1, &ebo);
    glNamedBufferData(ebo, sizeof(indices), indices, GL_STATIC_DRAW);
    glVertexArrayElementBuffer(vao, ebo);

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

    uint32_t program = glCreateProgram();

    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    while (!window.ShouldClose())
    {

        if (glfwGetKey(window.GetHandle(), GLFW_KEY_F1) == GLFW_PRESS)
            SaveScreenshot();

        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(program);
        glBindVertexArray(vao);

        glDrawElements(GL_TRIANGLES, 3, GL_UNSIGNED_INT, 0);

        glBindVertexArray(0);
        glUseProgram(0);

        window.SwapBuffers();
        window.PollEvents();
    }

    glDeleteProgram(program);

    glDeleteBuffers(1, &ebo);
    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
}
