#include "Plane.h"

Plane::Plane(Func2D f, float xMin, float xMax, float yMin, float yMax, int nx, int ny)
    : f_(std::move(f)), xMin_(xMin), xMax_(xMax), yMin_(yMin), yMax_(yMax), nx_(nx), ny_(ny) {}

void Plane::generate(std::vector<float>& vertices,
                     std::vector<unsigned int>& indices) const {
    for (int i = 0; i <= nx_; ++i) {
        float x = xMin_ + (xMax_ - xMin_) * i / nx_;
        for (int j = 0; j <= ny_; ++j) {
            float y = yMin_ + (yMax_ - yMin_) * j / ny_;
            vertices.insert(vertices.end(), {x, y, f_(x, y)});
        }
    }
    for (int i = 0; i < nx_; ++i)
        for (int j = 0; j < ny_; ++j) {
            unsigned int a = i * (ny_ + 1) + j;
            unsigned int b = a + (ny_ + 1);
            indices.insert(indices.end(), {a, b, a + 1, a + 1, b, b + 1});
        }
}