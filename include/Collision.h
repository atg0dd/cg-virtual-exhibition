#pragma once

#include <vector>

#include <glm/glm.hpp>

#include "Scene.h"

// Axis-aligned bounding box: the smallest box, with sides parallel to the
// X/Y/Z axes, that contains an object. Two corners describe it completely.
struct AABB
{
    glm::vec3 min{0.0f};   // corner with the smallest x, y, z
    glm::vec3 max{0.0f};   // corner with the largest x, y, z
};

// Keeps the visitor from walking through pedestals and exhibits   (Collision.cpp, teammate C)
namespace collision {

// One box per exhibit (pedestal + the model standing on it), in the SAME ORDER
// as 'exhibits', so boxes[i] belongs to exhibits[i]. Picking.cpp relies on that.
std::vector<AABB> buildExhibitBoxes(const std::vector<Exhibit>& exhibits);

// Moves 'position' (the camera) out of every box it is inside.
// 'radius' = how close the visitor may get to a box, in meters.
glm::vec3 pushOut(glm::vec3 position, float radius, const std::vector<AABB>& boxes);

} // namespace collision
