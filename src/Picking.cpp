// ============================================================================
//  Picking.cpp  -  TEAMMATE C (Baterdene): "Click an exhibit to select it"
// ============================================================================
//
//  Do Collision.cpp first: this file uses the same boxes (AABB).
//  Same branch is fine (feature/collision), or a new one: feature/picking
//
//  Goal: today you select an exhibit with the keys 1-6. After this task you
//  can also LEFT-CLICK on an exhibit: its info card opens and it glows.
//
//  The idea ("ray picking", 3 steps, one function each):
//      1. The mouse is a 2D point on the screen. Turn it into a 3D ray that
//         starts at the camera and goes "into" the screen through that pixel.
//      2. Test the ray against one box.                 (slab method)
//      3. Test it against every exhibit box, keep the closest hit.
//
//  Why the inverse matrices (step 1): the vertex shader goes
//      world --(view)--> camera space --(projection)--> screen
//  We have a screen point and want a world direction, so we go BACKWARD:
//      screen --(inverse projection)--> camera space --(inverse view)--> world
//
//  The engine already calls your functions on a left click (App.cpp,
//  App::onMouseClick). Until you fill them in, clicking does nothing.
//
//  Tasks:
//      TODO(C-3)  mouse position -> ray direction      rayDirection()
//      TODO(C-4)  ray vs box                           hitBox()
//      TODO(C-5)  closest exhibit                      closestHit()
// ============================================================================

#include "Picking.h"

namespace picking {

glm::vec3 rayDirection(double mouseX, double mouseY, int width, int height,
                       const glm::mat4& projection, const glm::mat4& view)
{
    // ---------------------------------------------------------------------
    // TODO(C-3): turn the mouse position into a world-space direction.
    //
    // a) Pixel -> NDC ("normalized device coordinates", -1..1 on both axes).
    //    Careful: the mouse y grows DOWNWARD, NDC y grows UPWARD.
    //        float x = 2.0f * mouseX / width - 1.0f;
    //        float y = 1.0f - 2.0f * mouseY / height;
    //
    // b) A point on the screen, pushed into the scene (z = -1 is the near plane):
    //        glm::vec4 clip(x, y, -1.0f, 1.0f);
    //
    // c) Undo the projection -> camera space. We only want a DIRECTION,
    //    so set z = -1 (forward) and w = 0 (directions don't move):
    //        glm::vec4 eye = glm::inverse(projection) * clip;
    //        eye = glm::vec4(eye.x, eye.y, -1.0f, 0.0f);
    //
    // d) Undo the view -> world space, and make it length 1:
    //        glm::vec3 world = glm::vec3(glm::inverse(view) * eye);
    //        return glm::normalize(world);
    //
    // Check: temporarily print the result (std::printf, #include <cstdio>)
    //        and click the CENTER of the window. It should be (almost) the
    //        same as the camera's front direction (looking straight ahead
    //        at the start: about (0, 0, -1)). Remove the print afterwards.
    // ---------------------------------------------------------------------


    float x = 2.0f * static_cast<float>(mouseX) / width - 1.0f;
    float y = 1.0f - 2.0f * static_cast<float>(mouseY) / height;

    glm::vec4 clip(x, y, -1.0f, 1.0f);

    glm::vec4 eye = glm::inverse(projection) * clip;
    eye = glm::vec4(eye.x, eye.y, -1.0f, 0.0f);

    glm::vec3 world = glm::vec3(glm::inverse(view) * eye);

    return glm::normalize(world);

}

bool hitBox(const Ray& ray, const AABB& box, float& distance)
{
    // ---------------------------------------------------------------------
    // TODO(C-4): the "slab method".
    //
    // A box is where 3 slabs overlap: the space between two x-planes, between
    // two y-planes and between two z-planes. For each axis, find WHEN (which t)
    // the ray enters and leaves that slab:
    //
    //     t1 = (box.min.x - ray.origin.x) / ray.direction.x
    //     t2 = (box.max.x - ray.origin.x) / ray.direction.x
    //     enter_x = min(t1, t2),   leave_x = max(t1, t2)
    //
    // Same for y and z. The ray is inside the box when it is inside ALL slabs:
    //     tEnter = the LARGEST of enter_x, enter_y, enter_z
    //     tLeave = the SMALLEST of leave_x, leave_y, leave_z
    //
    //     hit  if  tEnter <= tLeave  and  tLeave >= 0   (box not behind the camera)
    //     then distance = tEnter (or tLeave if tEnter < 0: camera is inside the box)
    //
    // Tip: write the x/y/z part once with a loop: for (int a = 0; a < 3; ++a)
    //      and use ray.origin[a], ray.direction[a], box.min[a], box.max[a].
    // Division by 0 (direction exactly 0 on an axis) gives +-infinity in C++
    // floats, and the min/max logic still works - you don't need a special case.
    //
    // Check: done together with C-5 below.
    // ---------------------------------------------------------------------

    float tEnter = -1e30f;
    float tLeave = 1e30f;

    for (int a = 0; a < 3; ++a)
    {
        if (ray.direction[a] == 0.0f)
        {
            if (ray.origin[a] < box.min[a] ||
                ray.origin[a] > box.max[a])
                return false;

            continue;
        }

        float t1 = (box.min[a] - ray.origin[a]) /
            ray.direction[a];

        float t2 = (box.max[a] - ray.origin[a]) /
            ray.direction[a];

        tEnter = glm::max(tEnter, glm::min(t1, t2));
        tLeave = glm::min(tLeave, glm::max(t1, t2));

        if (tEnter > tLeave)
            return false;
    }

    if (tLeave < 0.0f)
        return false;

    distance = (tEnter >= 0.0f) ? tEnter : tLeave;

    return true;
}

int closestHit(const Ray& ray, const std::vector<AABB>& boxes)
{
    // ---------------------------------------------------------------------
    // TODO(C-5): test every box, return the index of the closest one.
    //
    //     int best = -1;
    //     float bestDistance = a very big number, e.g. 1e30f
    //     for i = 0 .. boxes.size() - 1:
    //         float d;
    //         if hitBox(ray, boxes[i], d)  and  d < bestDistance:
    //             best = i;  bestDistance = d;
    //     return best;
    //
    // Why the closest: two exhibits can be in a line. You want the front one.
    //
    // Check: run, make sure the UI is visible (Tab). Left-click each exhibit:
    //        it glows and the info card switches to it. Click the floor or a
    //        wall: nothing changes. Click an exhibit BEHIND another one along
    //        the same line: the FRONT one is chosen.
    // ---------------------------------------------------------------------

    int best = -1;
    float bestDistance = 1e30f;

    for (int i = 0; i < static_cast<int>(boxes.size()); ++i)
    {
        float d;

        if (hitBox(ray, boxes[i], d) && d < bestDistance)
        {
            best = i;
            bestDistance = d;
        }
    }

    return best;
}

} // namespace picking
