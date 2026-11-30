#ifndef LAB2_APPLICATION_H
#define LAB2_APPLICATION_H

#include <functional>
#include <memory>
#include <string>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "Color.h"
#include "Input.h"

class Application {
public:
    using FrameFn = std::function<void()>;

    Application(int width, int height, const std::string& title);
    ~Application();

    bool isValid() const { return window_ != nullptr; }

    void setBackgroundColor(const Color& color) { backgroundColor_ = color; }
    Color backgroundColor() const { return backgroundColor_; }

    Input& input() { return *input_; }
    void requestClose() { glfwSetWindowShouldClose(window_, GLFW_TRUE); }

    int width() const { return width_; }
    int height() const { return height_; }
    float aspect() const { return static_cast<float>(width_) / height_; }

    void run(const FrameFn& onFrame);

private:
    static void onFramebufferResize(GLFWwindow* window, int width, int height);

    int width_ = 0;
    int height_ = 0;
    GLFWwindow* window_ = nullptr;
    Color backgroundColor_;
    std::unique_ptr<Input> input_;
};

#endif