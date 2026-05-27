cmake_minimum_required(VERSION 4.0)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

project(Nyth)

include(FetchContent)

find_package(OpenGL REQUIRED)

FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.4
)

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(glfw)

add_library(glad INTERFACE)
target_include_directories(glad INTERFACE vendor/glad/include)

add_library(stb INTERFACE)
target_include_directories(stb INTERFACE vendor/stb/include)

option(NYTH_UTILS "Build developer utilities" ON)

file(GLOB_RECURSE NYTH_SOURCES src/*.cpp src/*.hpp)
list(FILTER NYTH_SOURCES EXCLUDE REGEX ".*/Utils/.*")

add_executable(nyth)

target_sources(nyth PRIVATE ${NYTH_SOURCES})
target_link_libraries(nyth PRIVATE OpenGL::GL glfw glad stb)

if (NYTH_UTILS)
    file(GLOB_RECURSE NYTH_UTILS_SOURCES src/Utils/*.cpp src/Utils/*.hpp)
    target_sources(nyth PRIVATE ${NYTH_UTILS_SOURCES})
    target_compile_definitions(nyth PRIVATE NYTH_UTILS)
endif()
