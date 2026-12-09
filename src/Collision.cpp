// ============================================================================
//  Collision.cpp  -  the visitor cannot walk through exhibits and pedestals
//
//  Each exhibit, together with its pedestal, gets an axis-aligned bounding
//  box (AABB). Every frame, if the camera is inside a box, it is pushed out
//  through the NEAREST side only. The other axis keeps its movement, so the
//  visitor slides along the side instead of sticking to it.
//
//  Picture it from above (looking down at the floor, x to the right, z down):
//
//          box.min.x            box.max.x
//              +--------------------+  box.min.z
//              |                    |
//              |        * camera    |     camera is inside. Distances to the 4 sides:
//              |                    |       left  = camera.x - box.min.x   (big)
//              +--------------------+       right = box.max.x - camera.x   (big)
//                                   box.max.z
//                                           top   = camera.z - box.min.z   (big)
//                                           bottom= box.max.z - camera.z   (SMALL)
//                                   -> smallest is bottom -> set camera.z = box.max.z
//
// ============================================================================

#include "Collision.h"

namespace collision {

std::vector<AABB> buildExhibitBoxes(const std::vector<Exhibit>& exhibits)
{
    std::vector<AABB> boxes;

    // One box per exhibit, in the same order as the exhibit list. The box covers
    // the pedestal (from the floor) and the model on top of it.

    for (const Exhibit& e : exhibits)
    {
        float half = 0.5f * (e.transform.scale.x + 0.2f);

        const glm::vec3& p = e.transform.position;

        AABB box;
        box.min = glm::vec3(p.x - half, 0.0f, p.z - half);
        box.max = glm::vec3(p.x + half,
            p.y + e.transform.scale.y,
            p.z + half);

        boxes.push_back(box);
    }
    return boxes;
}

glm::vec3 pushOut(glm::vec3 position, float radius, const std::vector<AABB>& boxes)
{
    // Each box is grown by the camera radius on x and z, so the visitor stops
    // 'radius' meters before the real surface. Boxes below the camera are skipped
    // (flying over them with E), and the camera is only moved sideways.
    for (const AABB& box : boxes)
    {
        float minX = box.min.x - radius;
        float maxX = box.max.x + radius;
        float minZ = box.min.z - radius;
        float maxZ = box.max.z + radius;

        if (position.y - 1.5f > box.max.y)
            continue;

        if (position.x <= minX || position.x >= maxX ||
            position.z <= minZ || position.z >= maxZ)
            continue;

        float left = position.x - minX;
        float right = maxX - position.x;
        float back = position.z - minZ;
        float front = maxZ - position.z;

        if (left <= right && left <= back && left <= front)
            position.x = minX;
        else if (right <= back && right <= front)
            position.x = maxX;
        else if (back <= front)
            position.z = minZ;
        else
            position.z = maxZ;
    }
    return position;
}

} // namespace collision
