#include "Core/Application.h"
#include "render/camera/Camera.h"
#include "render/projection/Projection.h"
#include "geometry/Mesh.h"

#include <glad/glad.h>

#include <GLFW/glfw3.h>

int main() {
    Application app(800, 600, "Lab2");
    if (!app.isValid()) return -1;

    app.setBackgroundColor(Color{0.2f, 0.3f, 0.3f, 1.0f});

    Projection projection;
    Camera camera(6.0f);

    Mesh triangle(
        {
            -1.0f, -1.0f, 0.0f,
             1.0f, -1.0f, 0.0f,
             0.0f,  1.0f, 0.0f,
        },
        {0, 1, 2});

    app.input().addKeyListener([&](int key, int action) {
        if (action != GLFW_PRESS) return;
        if (key == GLFW_KEY_ESCAPE) app.requestClose();
        if (key == GLFW_KEY_P) projection.setMode(Projection::Mode::Perspective);
        if (key == GLFW_KEY_O) projection.setMode(Projection::Mode::Orthographic);
    });

    double lastTime = glfwGetTime();

    app.run([&] {
        double now = glfwGetTime();
        float dt = static_cast<float>(now - lastTime);
        lastTime = now;

        app.input().update();
        camera.update(dt,
                      app.input().isKeyDown(GLFW_KEY_A),
                      app.input().isKeyDown(GLFW_KEY_D),
                      app.input().isKeyDown(GLFW_KEY_W),
                      app.input().isKeyDown(GLFW_KEY_S));
        camera.updateAnalog(dt,
                            app.input().axis(GLFW_GAMEPAD_AXIS_RIGHT_X),
                            -app.input().axis(GLFW_GAMEPAD_AXIS_RIGHT_Y));

        projection.apply(app.aspect());

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        camera.apply();

        glColor3f(0.9f, 0.5f, 0.2f);
        triangle.draw();
    });

    return 0;
}