cmake_minimum_required(VERSION 4.4)
project(Lab2)

set(CMAKE_CXX_STANDARD 20)

list(APPEND CMAKE_PREFIX_PATH "C:/glfw")
find_package(glfw3 CONFIG REQUIRED)
find_package(OpenGL REQUIRED)

include(FetchContent)
FetchContent_Declare(
        glm
        GIT_REPOSITORY https://github.com/g-truc/glm.git
        GIT_TAG 1.0.1
)
FetchContent_MakeAvailable(glm)

add_executable(Lab2 main.cpp glad.c
        Core/Application.h
        Core/Application.cpp
        Core/Input.cpp
        render/projection/Projection.cpp
        render/projection/Projection.h
        render/camera/Camera.cpp
        render/camera/Camera.h)
target_include_directories(Lab2 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(Lab2 PRIVATE glfw OpenGL::GL glm::glm)