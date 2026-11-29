cmake_minimum_required(VERSION 4.4)
project(Lab2)

set(CMAKE_CXX_STANDARD 20)

list(APPEND CMAKE_PREFIX_PATH "C:/glfw")
find_package(glfw3 CONFIG REQUIRED)
find_package(OpenGL REQUIRED)

add_executable(Lab2 main.cpp glad.c)
target_include_directories(Lab2 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(Lab2 PRIVATE glfw OpenGL::GL)