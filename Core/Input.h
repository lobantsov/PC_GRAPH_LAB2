#ifndef LAB2_INPUT_H
#define LAB2_INPUT_H

#include <functional>
#include <vector>

struct GLFWwindow;

class Input {
public:
    using KeyCallback = std::function<void(int key, int action)>;

    explicit Input(GLFWwindow* window);
    ~Input();

    void update();

    bool isKeyDown(int key) const;

    float axis(int axisIndex) const;
    bool gamepadConnected() const { return gamepadConnected_; }

    std::size_t addKeyListener(KeyCallback callback);

private:
    static void keyCallbackThunk(GLFWwindow* window, int key, int scancode, int action, int mods);
    static float applyDeadZone(float v, float deadZone);

    GLFWwindow* window_;
    std::vector<KeyCallback> keyListeners_;

    bool gamepadConnected_ = false;
    float axes_[6] = {0, 0, 0, 0, 0, 0};
};

#endif