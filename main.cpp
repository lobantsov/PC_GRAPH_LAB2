#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <cmath>

#include "core/Application.h"
#include "geometry/shapes/dodecahedron/Dodecahedron.h"
#include "geometry/shapes/plane/Plane.h"
#include "geometry/shapes/sphere/Sphere.h"
#include "render/camera/Camera.h"
#include "render/projection/Projection.h"

int main() {
    Application app(800, 600, "Lab2");
    if (!app.isValid()) return -1;

    app.setBackgroundColor(Color{0.2f, 0.3f, 0.3f, 1.0f});

    Projection projection;
    Camera camera(5.0f);

    Plane plane([](float x, float y) { return std::sin(y) * std::sqrt(x); },
                0.0f, 4.0f, -3.0f, 3.0f, 40, 40);
    auto planeMesh = plane.build();

    Sphere sphere(1.0f, 20);
    auto sphereOctant = sphere.build();

    Dodecahedron dodecaShape(1.0f);
    auto dodeca = dodecaShape.build();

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
                            -app.input().axis(GLFW_GAMEPAD_AXIS_RIGHT_Y)),
                camera.zoom(dt, -app.input().axis(GLFW_GAMEPAD_AXIS_LEFT_Y));

        projection.apply(app.aspect());

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        camera.apply();

        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        glColor3f(0.2f, 0.6f, 0.9f);
        glPushMatrix();
        glTranslatef(-2.0f, 0.0f, 0.0f);
        planeMesh.draw();
        glPopMatrix();

        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        glColor3f(0.0f, 0.0f, 0.0f);
        glPushMatrix();
        glTranslatef(-3.0f, 0.0f, 0.0f);
        sphere.drawFull(sphereOctant);
        glPopMatrix();

        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        glColor3f(0.9f, 0.5f, 0.2f);
        glPushMatrix();
        glTranslatef(3.0f, 0.0f, 0.0f);
        dodeca.draw();
        glPopMatrix();
    });

    return 0;
}
