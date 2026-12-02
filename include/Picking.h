#pragma once

#include <vector>

#include <glm/glm.hpp>

#include "Collision.h"

// A half-line: starts at 'origin' and goes on forever along 'direction'.
// A point on it is  origin + t * direction  for t >= 0.
struct Ray
{
    glm::vec3 origin{0.0f};
    glm::vec3 direction{0.0f, 0.0f, -1.0f};   // unit length
};

// Click an exhibit with the mouse to select it   (Picking.cpp, teammate C)
namespace picking {

// The ray that starts at the camera and goes through the pixel under the mouse.
//   mouseX, mouseY   cursor position in window coordinates (0,0 = TOP-left corner)
//   width, height    window size in the same units
glm::vec3 rayDirection(double mouseX, double mouseY, int width, int height,
                       const glm::mat4& projection, const glm::mat4& view);

// Does the ray hit the box? If yes, 'distance' = t of the first hit point.
bool hitBox(const Ray& ray, const AABB& box, float& distance);

// Index of the closest box the ray hits, or -1 if it hits nothing.
int closestHit(const Ray& ray, const std::vector<AABB>& boxes);

} // namespace picking
