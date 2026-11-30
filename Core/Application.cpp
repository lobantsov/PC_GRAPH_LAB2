#include "Application.h"

#include <iostream>

Application::Application(int width, int height, const std::string& title)
    : width_(width), height_(height) {
    if (!glfwInit()) {
        std::cerr << "ERROR::GLFW::INIT_FAILED\n";
        return;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
    // glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_COMPAT_PROFILE);

    window_ = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
    if (!window_) {
        std::cerr << "ERROR::GLFW::WINDOW_FAILED\n";
        glfwTerminate();
        return;
    }

    glfwMakeContextCurrent(window_);
    glfwSetFramebufferSizeCallback(window_, onFramebufferResize);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "ERROR::GLAD::INIT_FAILED\n";
        glfwDestroyWindow(window_);
        window_ = nullptr;
        glfwTerminate();
        return;
    }

    int fbWidth, fbHeight;
    glfwGetFramebufferSize(window_, &fbWidth, &fbHeight);
    glViewport(0, 0, fbWidth, fbHeight);

    glEnable(GL_DEPTH_TEST);

    input_ = std::make_unique<Input>(window_);
}

Application::~Application() {
    input_.reset();
    if (window_) glfwDestroyWindow(window_);
    glfwTerminate();
}

void Application::run(const FrameFn& onFrame) {
    while (!glfwWindowShouldClose(window_)) {
        glClearColor(backgroundColor_.r, backgroundColor_.g, backgroundColor_.b, backgroundColor_.a);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        if (onFrame) onFrame();

        glfwSwapBuffers(window_);
        glfwPollEvents();
    }
}

void Application::onFramebufferResize(GLFWwindow*, int width, int height) {
    glViewport(0, 0, width, height);
}