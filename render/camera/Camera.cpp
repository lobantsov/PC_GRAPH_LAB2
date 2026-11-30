#include "Camera.h"

#include <cmath>

#include <glad/glad.h>
#include <GL/glu.h>

Camera::Camera(float radius) : radius_(radius) {
}

void Camera::updateAnalog(float dt, float yawInput, float pitchInput) {
    yaw_ += yawInput * speed_ * dt;
    pitch_ += pitchInput * speed_ * dt;

    const float limit = 1.5f;
    if (pitch_ > limit) pitch_ = limit;
    if (pitch_ < -limit) pitch_ = -limit;
}

void Camera::apply() const {
    float eyeX = radius_ * std::cos(pitch_) * std::sin(yaw_);
    float eyeY = radius_ * std::sin(pitch_);
    float eyeZ = radius_ * std::cos(pitch_) * std::cos(yaw_);

    gluLookAt(eyeX, eyeY, eyeZ,
              0.0, 0.0, 0.0,
              0.0, 1.0, 0.0);
}
