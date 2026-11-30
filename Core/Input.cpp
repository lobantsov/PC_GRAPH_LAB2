#include "Input.h"

#include <cmath>
#include <GLFW/glfw3.h>

namespace {
    constexpr float kDeadZone = 0.15f;
    constexpr int kGamepad = GLFW_JOYSTICK_1;
}

Input::Input(GLFWwindow* window) : window_(window) {
    glfwSetWindowUserPointer(window_, this);
    glfwSetKeyCallback(window_, keyCallbackThunk);
}

Input::~Input() {
    glfwSetKeyCallback(window_, nullptr);
    glfwSetWindowUserPointer(window_, nullptr);
}

void Input::update() {
    GLFWgamepadstate state;
    gamepadConnected_ = glfwJoystickIsGamepad(kGamepad) &&
                        glfwGetGamepadState(kGamepad, &state);
    if (!gamepadConnected_) {
        for (float& a : axes_) a = 0.0f;
        return;
    }
    for (int i = 0; i < 6; ++i) {
        axes_[i] = applyDeadZone(state.axes[i], kDeadZone);
    }
}

float Input::axis(int axisIndex) const {
    if (axisIndex < 0 || axisIndex >= 6) return 0.0f;
    return axes_[axisIndex];
}

bool Input::isKeyDown(int key) const {
    return glfwGetKey(window_, key) == GLFW_PRESS;
}

std::size_t Input::addKeyListener(KeyCallback callback) {
    keyListeners_.push_back(std::move(callback));
    return keyListeners_.size() - 1;
}

float Input::applyDeadZone(float v, float deadZone) {
    if (v > -deadZone && v < deadZone) return 0.0f;
    float sign = v > 0 ? 1.0f : -1.0f;
    return sign * (std::abs(v) - deadZone) / (1.0f - deadZone);
}

void Input::keyCallbackThunk(GLFWwindow* window, int key, int, int action, int) {
    Input* self = static_cast<Input*>(glfwGetWindowUserPointer(window));
    if (!self) return;
    for (auto& listener : self->keyListeners_) {
        listener(key, action);
    }
}