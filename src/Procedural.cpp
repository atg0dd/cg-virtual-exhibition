#include "Procedural.h"

#include <algorithm>
#include <cmath>

#include <glm/gtc/constants.hpp>

namespace procedural {

namespace {

// Appends one triangle with a flat normal (faceted look).
// 'outward' says which side is the outside: if the corners came in the wrong
// order, swap two of them so the triangle is counter-clockwise from outside
// (the GL default front face, so back-face culling keeps it).
void addTriangle(std::vector<Vertex>& out, glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 outward)
{
    glm::vec3 n = glm::cross(b - a, c - a);
    const float len = glm::length(n);
    if (len < 1e-7f)
        return;   // degenerate (e.g. the top cap when taper makes it a point)

    n /= len;
    if (glm::dot(n, outward) < 0.0f)
    {
        std::swap(b, c);
        n = -n;
    }

    out.push_back({a, n, glm::vec2(0.0f)});
    out.push_back({b, n, glm::vec2(0.0f)});
    out.push_back({c, n, glm::vec2(0.0f)});
}

} // namespace

std::vector<Vertex> twistedPrism(int sides, int segments, float twistDeg, float taper)
{
    sides = std::clamp(sides, 3, 64);
    segments = std::clamp(segments, 1, 256);
    taper = std::clamp(taper, 0.0f, 1.0f);

    const float radius = 0.5f;
    const float height = 1.0f;
    const float twist = glm::radians(twistDeg);

    // Corner k of ring i: the polygon at height t is rotated by twist*t and shrunk by taper*t
    auto corner = [&](int ring, int k) {
        const float t = static_cast<float>(ring) / segments;      // 0 at the bottom, 1 at the top
        const float angle = glm::two_pi<float>() * k / sides + twist * t;
        const float r = radius * (1.0f - taper * t);
        return glm::vec3(r * std::cos(angle), height * t, r * std::sin(angle));
    };

    std::vector<Vertex> out;
    out.reserve(static_cast<std::size_t>(sides) * (segments * 6 + 6));

    // Sides: each (ring, side) cell is a quad a-b-c-d split into two triangles.
    // Twisted quads are not flat, so the two halves get different normals:
    // that crease is what gives the sculpture its folded-paper look.
    for (int i = 0; i < segments; ++i)
    {
        for (int k = 0; k < sides; ++k)
        {
            const glm::vec3 a = corner(i, k);
            const glm::vec3 b = corner(i, k + 1);
            const glm::vec3 c = corner(i + 1, k + 1);
            const glm::vec3 d = corner(i + 1, k);

            // Outward = away from the vertical axis, through the triangle's center
            glm::vec3 m1 = (a + b + c) / 3.0f;
            glm::vec3 m2 = (a + c + d) / 3.0f;
            addTriangle(out, a, b, c, glm::vec3(m1.x, 0.0f, m1.z));
            addTriangle(out, a, c, d, glm::vec3(m2.x, 0.0f, m2.z));
        }
    }

    // Caps: a fan from the center of the bottom and top polygons
    const glm::vec3 bottomCenter(0.0f, 0.0f, 0.0f);
    const glm::vec3 topCenter(0.0f, height, 0.0f);
    for (int k = 0; k < sides; ++k)
    {
        addTriangle(out, bottomCenter, corner(0, k), corner(0, k + 1), glm::vec3(0.0f, -1.0f, 0.0f));
        addTriangle(out, topCenter, corner(segments, k), corner(segments, k + 1), glm::vec3(0.0f, 1.0f, 0.0f));
    }

    return out;
}

} // namespace procedural
