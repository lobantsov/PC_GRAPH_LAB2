#ifndef LAB2_DODECAHEDRON_H
#define LAB2_DODECAHEDRON_H

#include <vector>

#include "../Shape.h"

class Dodecahedron : public Shape {
public:
    Dodecahedron(float radius);

protected:
    void generate(std::vector<float>& vertices,
                  std::vector<unsigned int>& indices) const override;

private:
    float radius_;
};

#endif