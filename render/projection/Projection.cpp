#include "Projection.h"

#include <glad/glad.h>

void Projection::apply(float aspect) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    if (mode_ == Mode::Perspective) {
        glFrustum(-aspect, aspect, -1.0, 1.0, 1.0, 100.0);
    } else {
        glOrtho(-2.0 * aspect, 2.0 * aspect, -2.0, 2.0, 1.0, 100.0);
    }

    glMatrixMode(GL_MODELVIEW);
}