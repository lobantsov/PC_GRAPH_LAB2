#include "Dodecahedron.h"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <vector>

namespace {
    struct V3 { float x, y, z; };

    float dot(const V3& a, const V3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

    V3 sub(const V3& a, const V3& b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }

    V3 cross(const V3& a, const V3& b) {
        return {a.y * b.z - a.z * b.y,
                a.z * b.x - a.x * b.z,
                a.x * b.y - a.y * b.x};
    }

    V3 normalize(const V3& v) {
        float len = std::sqrt(dot(v, v));
        return {v.x / len, v.y / len, v.z / len};
    }
}

Dodecahedron::Dodecahedron(float radius) : radius_(radius) {}

void Dodecahedron::generate(std::vector<float>& vertices,
                            std::vector<unsigned int>& indices) const {
    const float phi = (1.0f + std::sqrt(5.0f)) / 2.0f;
    const float ip  = 1.0f / phi;

    std::vector<V3> pts;
    for (float sx : {-1.0f, 1.0f})
        for (float sy : {-1.0f, 1.0f})
            for (float sz : {-1.0f, 1.0f})
                pts.push_back({sx, sy, sz});

    for (float s1 : {-1.0f, 1.0f})
        for (float s2 : {-1.0f, 1.0f}) {
            pts.push_back({0.0f,     s1 * ip,  s2 * phi});
            pts.push_back({s1 * ip,  s2 * phi, 0.0f});
            pts.push_back({s2 * phi, 0.0f,     s1 * ip});
        }

    std::vector<V3> normals;
    for (float s1 : {-1.0f, 1.0f})
        for (float s2 : {-1.0f, 1.0f}) {
            normals.push_back({0.0f,     s1 * phi, s2});
            normals.push_back({s2,       0.0f,     s1 * phi});
            normals.push_back({s1 * phi, s2,       0.0f});
        }

    const float k = radius_ / std::sqrt(3.0f);

    for (const V3& p : pts)
        vertices.insert(vertices.end(), {p.x * k, p.y * k, p.z * k});

    for (const V3& n : normals) {
        std::vector<unsigned int> ids(pts.size());
        std::iota(ids.begin(), ids.end(), 0u);
        std::sort(ids.begin(), ids.end(), [&](unsigned a, unsigned b) {
            return dot(pts[a], n) > dot(pts[b], n);
        });
        std::vector<unsigned int> face(ids.begin(), ids.begin() + 5);

        V3 c{0.0f, 0.0f, 0.0f};
        for (unsigned int i : face) {
            c.x += pts[i].x; c.y += pts[i].y; c.z += pts[i].z;
        }
        c = {c.x / 5.0f, c.y / 5.0f, c.z / 5.0f};

        const V3 nn = normalize(n);
        const V3 u  = normalize(sub(pts[face[0]], c));
        const V3 w  = cross(nn, u);

        std::sort(face.begin(), face.end(), [&](unsigned int a, unsigned int b) {
            V3 va = sub(pts[a], c);
            V3 vb = sub(pts[b], c);
            return std::atan2(dot(va, w), dot(va, u)) <
                   std::atan2(dot(vb, w), dot(vb, u));
        });

        for (int i = 1; i <= 3; ++i)
            indices.insert(indices.end(), {face[0], face[i], face[i + 1]});
    }
}