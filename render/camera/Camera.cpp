#include "Camera.h"

#include <cmath>

extern "C" void gluLookAt(double eyeX, double eyeY, double eyeZ,
                          double centerX, double centerY, double centerZ,
                          double upX, double upY, double upZ);


Camera::Camera(float radius) : radius_(radius) {
}

void Camera::update(float dt, bool left, bool right, bool up, bool down) {
    float yaw = (right ? 1.0f : 0.0f) - (left ? 1.0f : 0.0f);
    float pitch = (up ? 1.0f : 0.0f) - (down ? 1.0f : 0.0f);
    updateAnalog(dt, yaw, pitch);
}

void Camera::updateAnalog(float dt, float yawInput, float pitchInput) {
    yaw_ += yawInput * speed_ * dt;
    pitch_ += pitchInput * speed_ * dt;

    const float limit = 1.5f;
    if (pitch_ > limit) pitch_ = limit;
    if (pitch_ < -limit) pitch_ = -limit;
}

void Camera::zoom(float dt, float input) {
    radius_ -= input * zoomSpeed_ * dt;

    if (radius_ < minRadius_) radius_ = minRadius_;
    if (radius_ > maxRadius_) radius_ = maxRadius_;
}

void Camera::apply() const {
    float eyeX = radius_ * std::cos(pitch_) * std::sin(yaw_);
    float eyeY = radius_ * std::sin(pitch_);
    float eyeZ = radius_ * std::cos(pitch_) * std::cos(yaw_);

    gluLookAt(eyeX, eyeY, eyeZ,
              0.0, 0.0, 0.0,
              0.0, 1.0, 0.0);
}
