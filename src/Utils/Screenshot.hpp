#pragma once

#ifdef NYTH_UTILS

#include <cstdint>

namespace Utils
{

class Screenshot
{
public:
    static void Capture(uint32_t width, uint32_t height);
};

} // namespace Utils

#endif
