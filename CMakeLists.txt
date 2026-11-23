cmake_minimum_required(VERSION 3.20)
project(environment_check LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Always built: compiler, standard, build system. Works in either container.
add_executable(environment-check src/environment_check.cpp)
target_compile_options(environment-check PRIVATE -Wall -Wextra)
# The program prints the CMake that configured it; only CMake knows that.
target_compile_definitions(environment-check
                           PRIVATE CHECK_CMAKE_VERSION="${CMAKE_VERSION}")

# Built only in the GAME container, where the X11/OpenGL headers exist.
# Off by default so the plain container is not asked to do the impossible --
# the whole point of this repo is a clear message, never a confusing error.
option(GRAPHICS "Also build the graphics check (game container only)" OFF)
if(GRAPHICS)
    include(FetchContent)
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
        raylib
        URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.tar.gz
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    FetchContent_MakeAvailable(raylib)
    target_compile_options(raylib PRIVATE -w)

    add_executable(graphics-check src/graphics_check.cpp)
    target_link_libraries(graphics-check PRIVATE raylib)
    target_compile_options(graphics-check PRIVATE -Wall -Wextra)
endif()
