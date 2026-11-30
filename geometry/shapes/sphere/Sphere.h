#ifndef LAB2_SPHERE_H
#define LAB2_SPHERE_H

#include "..\Shape.h"

// Генерує один октант сфери (x, y, z ≥ 0).
// Повну сферу малюємо через дзеркала в методі drawFull().
class Sphere : public Shape {
public:
    Sphere(float radius, int n);

    void drawFull(const Mesh& octant) const;

protected:
    void generate(std::vector<float>& vertices,
                  std::vector<unsigned int>& indices) const override;

private:
    float radius_;
    int n_;
};

#endif