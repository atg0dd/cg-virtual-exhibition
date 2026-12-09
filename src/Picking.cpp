// ============================================================================
//  Picking.cpp  -  left-click an exhibit to select it (ray picking)
//
//    1. The mouse is a 2D point on the screen. It is turned into a 3D ray that
//       starts at the camera and goes into the screen through that pixel.
//    2. The ray is tested against each exhibit's box (slab method).
//    3. The closest hit wins, so the front exhibit is picked, not one behind it.
//
//  Testing a handful of boxes instead of ~280,000 triangles costs almost nothing.
//
//  Why the inverse matrices (step 1): the vertex shader goes
//      world --(view)--> camera space --(projection)--> screen
//  We have a screen point and want a world direction, so we go BACKWARD:
//      screen --(inverse projection)--> camera space --(inverse view)--> world
//
// ============================================================================

#include "Picking.h"

namespace picking {

glm::vec3 rayDirection(double mouseX, double mouseY, int width, int height,
                       const glm::mat4& projection, const glm::mat4& view)
{
    // Pixel -> NDC (-1..1; mouse y grows down, NDC y grows up) -> undo the
    // projection to get a camera-space direction (z = -1 forward, w = 0 since
    // it is a direction) -> undo the view to get it in world space.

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
    // Slab method: a box is where three slabs (x, y, z) overlap. For each axis,
    // find the ray parameter t where it enters and leaves the slab. The ray hits
    // the box if the latest entry comes before the earliest exit, and the exit is
    // not behind the camera. Division by 0 gives +-infinity, which the min/max
    // logic handles without a special case.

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
    // Closest hit wins: two exhibits can lie on the same line of sight.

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
