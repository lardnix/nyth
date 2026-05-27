#include <print>
#ifdef NYTH_UTILS

#include "Screenshot.hpp"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb/stb_image_write.h>

#include <glad/gl.h>

#include <chrono>
#include <vector>

namespace Utils
{

static std::string GenerateName()
{
    auto now  = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);

    std::tm tm{};

    localtime_r(&time, &tm);

    return std::format(
        "screenshot_{:04}{:02}{:02}_{:02}{:02}{:02}.png", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday, tm.tm_hour, tm.tm_min, tm.tm_sec);
}

void Screenshot::Capture(uint32_t width, uint32_t height)
{
    std::vector<unsigned char> pixels(width * height * 3);
    glReadPixels(0, 0, width, height, GL_RGB, GL_UNSIGNED_BYTE, pixels.data());

    stbi_flip_vertically_on_write(true);

    std::string filename = GenerateName();
    if (stbi_write_png(filename.c_str(), width, height, 3, pixels.data(), width * 3))
        std::println("[UTILS]: Screenshot saved to {}", filename);
    else
        std::println("[ERROR]: failed to save screenshot");
}

} // namespace Utils

#endif
