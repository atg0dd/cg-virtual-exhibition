// ============================================================================
//  Collision.cpp  -  TEAMMATE C (Baterdene): "Don't walk through the exhibits"
// ============================================================================
//
//  Goal: right now the camera only stays inside the room walls. You can walk
//  straight through a pedestal. After this task the visitor bumps into every
//  pedestal and slides along its side, like a real wall.
//
//  This is the "Acceleration / collision detection" advanced feature from the
//  project guide, so it is worth real points. Be ready to explain it.
//
//  The idea (2 steps, one function each):
//      1. Put an invisible box (AABB) around each pedestal + its model.
//      2. Every frame: if the camera is inside a box, push it out the SHORTEST
//         way. Shortest = the side it is closest to. That is what makes it slide.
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
//  How to work:
//      git checkout main && git pull && git checkout -b feature/collision
//      Do the TODOs in order. Rebuild + run after EACH one and test it.
//      Commit after each TODO, push, open a Pull Request.
//
//  Tasks (this file):
//      TODO(C-1)  one box per exhibit                   buildExhibitBoxes()
//      TODO(C-2)  push the camera out of the boxes      pushOut()
//  Tasks (Picking.cpp, after this file works - same AABB boxes):
//      TODO(C-3)  mouse position -> ray
//      TODO(C-4)  ray vs box test
//      TODO(C-5)  pick the closest exhibit
//
//  You only edit Collision.cpp and Picking.cpp. The engine already calls your
//  functions every frame (App.cpp) - until you fill them in they do nothing.
//
//  glm in 30 seconds:
//      glm::vec3 p(1.0f, 2.0f, 3.0f);   p.x, p.y, p.z
//      glm::min(a, b), glm::max(a, b)    smaller / bigger of two numbers
//      std::min(a, b) works too (add #include <algorithm>)
// ============================================================================

#include "Collision.h"

namespace collision {

std::vector<AABB> buildExhibitBoxes(const std::vector<Exhibit>& exhibits)
{
    std::vector<AABB> boxes;

    // ---------------------------------------------------------------------
    // TODO(C-1): add one AABB for every exhibit, in the same order.
    //
    // What you know about exhibit e (see Room.cpp, buildPedestals):
    //     e.transform.position      the TOP CENTER of the pedestal (x, height, z)
    //     the pedestal              0.8 m wide and deep, from the floor (y = 0) up to position.y
    //     e.transform.scale.x       how wide the model on top is (0.9 = 0.9 m)
    //     e.transform.scale.y       how tall the model on top is
    //     the sculpture             has no pedestal: position.y = 0, it stands on the floor
    //
    // So for each exhibit:
    //     half = the bigger of 0.4 (half the pedestal) and 0.5 * scale.x (half the model)
    //     box.min = ( x - half,  0,                     z - half )
    //     box.max = ( x + half,  position.y + scale.y,  z + half )
    //
    // Pattern:
    //     for (const Exhibit& e : exhibits)
    //     {
    //         AABB box;
    //         box.min = glm::vec3(...);
    //         box.max = glm::vec3(...);
    //         boxes.push_back(box);
    //     }
    //
    // Check: nothing visible yet (the boxes are invisible). It must still build.
    //        Bonus: std::printf the first box's min and max (#include <cstdio>)
    //        and check the numbers against ExhibitData.cpp. Remove it afterwards.
    // ---------------------------------------------------------------------

    for (const Exhibit& e : exhibits)
    {
        float half = glm::max(0.4f, 0.5f * e.transform.scale.x);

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
    // ---------------------------------------------------------------------
    // TODO(C-2): push the camera out of every box it is inside.
    //
    // The visitor is not a point: grow each box by 'radius' on the x and z
    // sides first, so you stop 'radius' meters before the real box.
    //
    // For each box:
    //     1. grown box:   minX = box.min.x - radius,  maxX = box.max.x + radius
    //                     minZ = box.min.z - radius,  maxZ = box.max.z + radius
    //     2. if position.y > box.max.y  -> skip this box (you flew over it with E)
    //     3. if position is NOT inside the grown box on x AND z -> skip it
    //        (inside on x means  minX < position.x < maxX, same for z)
    //     4. the 4 distances to the sides (see the picture at the top):
    //            left  = position.x - minX      right = maxX - position.x
    //            back  = position.z - minZ      front = maxZ - position.z
    //     5. find the smallest one and move ONLY that coordinate to that side:
    //            smallest is left  -> position.x = minX
    //            smallest is right -> position.x = maxX
    //            smallest is back  -> position.z = minZ
    //            smallest is front -> position.z = maxZ
    //
    // Never change position.y: you push sideways only.
    //
    // Check: run, walk (W) straight into the teapot pedestal. You stop.
    //        Hold W and A together: you slide along the side instead of sticking.
    //        Fly up with E above a pedestal: you can pass over it.
    //        Walk into the sculpture in the middle (it has no pedestal): you stop too.
    // ---------------------------------------------------------------------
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
