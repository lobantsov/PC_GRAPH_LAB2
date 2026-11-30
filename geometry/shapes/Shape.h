#ifndef LAB2_SHAPE_H
#define LAB2_SHAPE_H

#include <vector>

#include "../Mesh.h"

class Shape {
public:
    virtual ~Shape() = default;

    Mesh build() const;

protected:
    virtual void generate(std::vector<float>& vertices,
                          std::vector<unsigned int>& indices) const = 0;
};

#endif