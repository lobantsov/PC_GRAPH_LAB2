#ifndef LAB2_PROJECTION_H
#define LAB2_PROJECTION_H

class Projection {
public:
    enum class Mode { Perspective, Orthographic };

    void apply(float aspect);
    void setMode(Mode mode) { mode_ = mode; }
    Mode mode() const { return mode_; }

private:
    Mode mode_ = Mode::Perspective;
};

#endif