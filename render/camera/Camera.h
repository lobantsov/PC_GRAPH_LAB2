#ifndef LAB2_CAMERA_H
#define LAB2_CAMERA_H

class Camera {
public:
    Camera(float radius);

    void updateAnalog(float dt, float yawInput, float pitchInput);

    void update(float dt, bool left, bool right, bool up, bool down);

    void zoom(float dt, float input);

    void apply() const;

private:
    float radius_;
    float yaw_ = 0.0f;
    float pitch_ = 0.3f;
    float speed_ = 1.5f;
    float zoomSpeed_ = 5.0f;
    float minRadius_ = 2.0f;
    float maxRadius_ = 30.0f;
};

#endif
