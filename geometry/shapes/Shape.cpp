#include "Shape.h"

Mesh Shape::build() const {
    std::vector<float> vertices;
    std::vector<unsigned int> indices;
    generate(vertices, indices);
    return Mesh(vertices, indices);
}