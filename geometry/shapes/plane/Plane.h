#ifndef LAB2_PLANE_H
#define LAB2_PLANE_H

#include <functional>

#include "../Shape.h"

class Plane : public Shape {
public:
    using Func2D = std::function<float(float, float)>;

    Plane(Func2D f, float xMin, float xMax, float yMin, float yMax, int nx, int ny);

protected:
    void generate(std::vector<float>& vertices,
                  std::vector<unsigned int>& indices) const override;

private:
    Func2D f_;
    float xMin_, xMax_, yMin_, yMax_;
    int nx_, ny_;
};

#endif