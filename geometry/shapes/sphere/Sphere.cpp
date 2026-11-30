#include "Sphere.h"

#include <cmath>

#include <glad/glad.h>

namespace {
    constexpr float kHalfPi = 1.57079632679f;
}

Sphere::Sphere(float radius, int n) : radius_(radius), n_(n) {}

void Sphere::generate(std::vector<float>& vertices,
                      std::vector<unsigned int>& indices) const {
    for (int i = 0; i <= n_; ++i) {
        float theta = kHalfPi * i / n_;
        for (int j = 0; j <= n_; ++j) {
            float phi = kHalfPi * j / n_;
            vertices.insert(vertices.end(), {
                radius_ * std::sin(theta) * std::cos(phi),
                radius_ * std::sin(theta) * std::sin(phi),
                radius_ * std::cos(theta)
            });
        }
    }
    for (int i = 0; i < n_; ++i)
        for (int j = 0; j < n_; ++j) {
            unsigned int a = i * (n_ + 1) + j;
            unsigned int b = a + (n_ + 1);
            indices.insert(indices.end(), {a, b, a + 1, a + 1, b, b + 1});
        }
}

void Sphere::drawFull(const Mesh& octant) const {
    glDisable(GL_CULL_FACE);
    for (int sx : {1, -1})
        for (int sy : {1, -1})
            for (int sz : {1, -1}) {
                glPushMatrix();
                glScalef(sx, sy, sz);
                octant.draw();
                glPopMatrix();
            }
    glEnable(GL_CULL_FACE);
}