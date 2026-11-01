cmake_minimum_required(VERSION 3.20)
project(VirtualExhibition LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if (NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# ---------------------------------------------------------------------------
# Dependencies (downloaded automatically on first configure)
# ---------------------------------------------------------------------------
include(FetchContent)

set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL        OFF CACHE BOOL "" FORCE)

FetchContent_Declare(glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG        3.4
    GIT_SHALLOW    TRUE)

FetchContent_Declare(glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG        1.0.1
    GIT_SHALLOW    TRUE)

FetchContent_Declare(imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG        v1.91.9
    GIT_SHALLOW    TRUE)

FetchContent_MakeAvailable(glfw glm imgui)

# GLAD: OpenGL 4.1 core loader, generated once and kept in external/glad
add_library(glad STATIC external/glad/src/gl.c)
target_include_directories(glad PUBLIC external/glad/include)

# ImGui has no CMakeLists.txt, so we build it ourselves (+ GLFW/OpenGL3 backends)
add_library(imgui STATIC
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/imgui_demo.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp)
target_include_directories(imgui PUBLIC
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends)
target_link_libraries(imgui PUBLIC glfw)

# ---------------------------------------------------------------------------
# Application
# ---------------------------------------------------------------------------
file(GLOB_RECURSE APP_SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_executable(exhibition ${APP_SOURCES})

target_include_directories(exhibition PRIVATE include)
# SYSTEM: don't show warnings from the third-party stb header
target_include_directories(exhibition SYSTEM PRIVATE external/stb)
target_link_libraries(exhibition PRIVATE glad glfw glm::glm imgui)

# Absolute paths to shaders/ and assets/, so the program finds them
# no matter which folder you run it from. Editing a shader needs no rebuild.
target_compile_definitions(exhibition PRIVATE
    SHADER_DIR="${CMAKE_SOURCE_DIR}/shaders/"
    ASSET_DIR="${CMAKE_SOURCE_DIR}/assets/")

if(MSVC)
    target_compile_options(exhibition PRIVATE /W4)
else()
    target_compile_options(exhibition PRIVATE -Wall -Wextra)
endif()
