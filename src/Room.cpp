// ============================================================================
//  Room.cpp  -  TEAMMATE A: "Build the exhibition hall"
// ============================================================================
//
//  Goal: turn the empty floor into a closed room with a pedestal under every
//  exhibit. Everything here is a BOX: the Renderer draws each SceneObject as a
//  unit cube (1 x 1 x 1, centered on its position) that is then
//      - stretched by   transform.scale    (width, height, depth in meters)
//      - moved to       transform.position (the CENTER of the box)
//
//  Coordinates (meters, see Room.h):
//      x : left (-)  / right (+)      room goes from -WIDTH/2  to +WIDTH/2
//      y : down (-)  / up (+)         floor is y = 0, ceiling is y = HEIGHT
//      z : back (-)  / front (+)      room goes from -DEPTH/2  to +DEPTH/2
//      The camera starts near the FRONT wall looking toward the BACK wall.
//
//  How to work:
//      git checkout main && git pull && git checkout -b feature/room
//      Do the TODOs in order. Rebuild + run after EACH one and look at the result.
//      Commit after each TODO, push, open a Pull Request.
//
//  Tasks:
//      TODO(A-1)  4 walls
//      TODO(A-2)  ceiling
//      TODO(A-3)  pedestals under the exhibits
//      TODO(A-4)  (no code) model files in assets/models/  - see the bottom of this file
//
//  You only edit THIS file (+ assets/models/ and ASSETS.md).
// ============================================================================

#include "Room.h"

#include <cmath>

namespace room {

std::vector<SceneObject> buildRoom()
{
    std::vector<SceneObject> parts;

    // ---------------------------------------------------------------------
    // EXAMPLE (done for you): the floor.
    // A thin box: as wide and deep as the room, WALL_THICKNESS tall.
    // Its center sits half a thickness below y = 0, so its top surface is
    // exactly at y = 0.
    // ---------------------------------------------------------------------
    SceneObject floor;
    floor.transform.position = glm::vec3(0.0f, -WALL_THICKNESS * 0.5f, 0.0f);
    floor.transform.scale    = glm::vec3(WIDTH, WALL_THICKNESS, DEPTH);
    floor.material.color     = glm::vec3(0.55f, 0.38f, 0.24f);   // warm wood brown
    floor.material.shininess = 16.0f;
    parts.push_back(floor);

    // ---------------------------------------------------------------------
    // TODO(A-1): add the 4 walls.
    //
    // Back wall (first one, hints are complete):
    //     center:  x = 0,  y = HEIGHT / 2,  z = -DEPTH / 2
    //     scale:   WIDTH  x  HEIGHT  x  WALL_THICKNESS
    //     color:   a light museum wall color, e.g. (0.85, 0.83, 0.78)
    //     shininess: low (walls are matte), e.g. 8
    //
    // Then the front wall (same as the back one, but z = +DEPTH / 2),
    // and the left and right walls:
    //     center:  x = -WIDTH / 2  (left)  or  +WIDTH / 2  (right),  y = HEIGHT / 2,  z = 0
    //     scale:   which side is thin now?  Think about which way the wall faces.
    //
    // Pattern to copy:
    //     SceneObject backWall;
    //     backWall.transform.position = glm::vec3(...);
    //     backWall.transform.scale    = glm::vec3(...);
    //     backWall.material.color     = glm::vec3(...);
    //     backWall.material.shininess = ...;
    //     parts.push_back(backWall);
    //
    // Check: run the program, walk around (WASD + hold right mouse to look).
    //        You should be fully enclosed. Walk to each wall to check it.
    // ---------------------------------------------------------------------
    
SceneObject backWall;
backWall.transform.position = glm::vec3(0.0f, HEIGHT / 2.0f, -DEPTH / 2.0f);
backWall.transform.scale = glm::vec3(WIDTH, HEIGHT, WALL_THICKNESS);
backWall.material.color = glm::vec3(0.93f, 0.91f, 0.87f);
backWall.material.shininess = 8.0f;
parts.push_back(backWall);

SceneObject frontWall = backWall;
frontWall.transform.position.z = DEPTH / 2.0f;
parts.push_back(frontWall);

SceneObject leftWall = backWall;
leftWall.transform.position = glm::vec3(-WIDTH / 2.0f, HEIGHT / 2.0f, 0.0f);
leftWall.transform.scale = glm::vec3(WALL_THICKNESS, HEIGHT, DEPTH);
parts.push_back(leftWall);

SceneObject rightWall = leftWall;
rightWall.transform.position.x = WIDTH / 2.0f;
parts.push_back(rightWall);


    // ---------------------------------------------------------------------
    // TODO(A-2): add the ceiling.
    //     Like the floor, but its BOTTOM surface must be at y = HEIGHT.
    //     (Hint: the floor's TOP is at 0 because its center is at -thickness/2.)
    //     Pick a slightly darker color than the walls so the edges are visible.
    //
    // Check: press E to fly up. You must hit the ceiling and see it from below.
    //        If the light (a point near the ceiling) is ABOVE your ceiling,
    //        everything goes dark - then your ceiling is too low.
    // ---------------------------------------------------------------------


SceneObject ceiling;
ceiling.transform.position = glm::vec3(0.0f, HEIGHT + WALL_THICKNESS * 0.5f, 0.0f);
ceiling.transform.scale = glm::vec3(WIDTH, WALL_THICKNESS, DEPTH);
ceiling.material.color = glm::vec3(0.30f, 0.24f, 0.19f);
ceiling.material.shininess = 8.0f;
parts.push_back(ceiling);
// E-3: White baseboards
SceneObject backBaseboard;
backBaseboard.transform.position = glm::vec3(0.0f, 0.06f, -5.885f);
backBaseboard.transform.scale = glm::vec3(WIDTH - 0.4f, 0.12f, 0.03f);
backBaseboard.material.color = glm::vec3(0.96f, 0.95f, 0.93f);
backBaseboard.material.shininess = 16.0f;
parts.push_back(backBaseboard);

SceneObject frontBaseboard = backBaseboard;
frontBaseboard.transform.position.z = 5.885f;
parts.push_back(frontBaseboard);

SceneObject leftBaseboard = backBaseboard;
leftBaseboard.transform.position = glm::vec3(-7.885f, 0.06f, 0.0f);
leftBaseboard.transform.scale = glm::vec3(0.03f, 0.12f, DEPTH - 0.4f);
parts.push_back(leftBaseboard);

SceneObject rightBaseboard = leftBaseboard;
rightBaseboard.transform.position.x = 7.885f;
parts.push_back(rightBaseboard);

// Decorative computer graphics wall artwork
const float artX = WIDTH / 2.0f - WALL_THICKNESS / 2.0f - 0.06f;

// Main dark background
SceneObject art;
art.transform.position = glm::vec3(artX, 2.4f, 0.0f);
art.transform.scale = glm::vec3(0.08f, 2.0f, 3.8f);
art.material.color = glm::vec3(0.12f, 0.13f, 0.16f);
art.material.shininess = 12.0f;
parts.push_back(art);

// Decorative geometric forms
SceneObject shape1;
shape1.transform.position = glm::vec3(artX - 0.06f, 2.5f, -1.1f);
shape1.transform.scale = glm::vec3(0.12f, 1.1f, 0.8f);
shape1.material.color = glm::vec3(0.75f, 0.48f, 0.30f);
parts.push_back(shape1);

SceneObject shape2;
shape2.transform.position = glm::vec3(artX - 0.06f, 2.5f, 0.0f);
shape2.transform.scale = glm::vec3(0.12f, 1.4f, 0.8f);
shape2.material.color = glm::vec3(0.75f, 0.78f, 0.82f);
parts.push_back(shape2);

SceneObject shape3;
shape3.transform.position = glm::vec3(artX - 0.06f, 2.5f, 1.1f);
shape3.transform.scale = glm::vec3(0.12f, 1.0f, 0.8f);
shape3.material.color = glm::vec3(0.70f, 0.35f, 0.25f);
parts.push_back(shape3);
    return parts;
}

std::vector<SceneObject> buildPedestals(const std::vector<Exhibit>& exhibits)
{
    std::vector<SceneObject> pedestals;

    // ---------------------------------------------------------------------
    // TODO(A-3): one pedestal under every exhibit.
    //
    // Each exhibit stands at exhibit.transform.position. Its y value is how
    // high the exhibit stands = how tall the pedestal must be.
    //
    //     for (const Exhibit& e : exhibits)
    //     {
    //         float height = e.transform.position.y;
    //         if (height <= 0.0f)
    //             continue;               // standing on the floor, no pedestal
    //
    //         SceneObject p;
    //         p.transform.position = ...  // same x and z as the exhibit;
    //                                     // y = middle of the pedestal (box is centered!)
    //         p.transform.scale    = ...  // e.g. 0.8 wide, 'height' tall, 0.8 deep
    //         p.material.color     = ...  // e.g. dark grey or marble white
    //         p.material.shininess = ...
    //         pedestals.push_back(p);
    //     }
    //
    // Check: every exhibit sits exactly on top of a pedestal - not floating,
    //        not sunk in. Select an exhibit in the Control Panel and drag its
    //        Position: the pedestal must follow (this function runs every frame).
    //
    // Bonus: make the pedestal width follow the exhibit size
    //        (e.transform.scale.x) so big models get big pedestals.
    // ---------------------------------------------------------------------


    
    for (const Exhibit& e : exhibits)
    {
        float height = e.transform.position.y;

        if (height <= 0.0f)
            continue;

        // Main ivory pedestal
        SceneObject p;
        p.transform.position = glm::vec3(
            e.transform.position.x,
            height / 2.0f,
            e.transform.position.z
        );

        p.transform.scale = glm::vec3(
            e.transform.scale.x + 0.2f,
            height,
            e.transform.scale.x + 0.2f
        );

        p.material.color = glm::vec3(0.92f, 0.92f, 0.90f);
        p.material.shininess = 16.0f;

        pedestals.push_back(p);

        // Dark nameplate on the side that faces the middle of the room
        // (the +-x or +-z side, whichever points more toward the center)
        const float halfWidth = 0.5f * p.transform.scale.x;
        const float out = halfWidth + 0.0125f;   // half the plaque's thickness sticks out
        glm::vec3 side(0.0f, 0.0f, 1.0f);
        if (std::abs(e.transform.position.x) > std::abs(e.transform.position.z))
            side = glm::vec3(e.transform.position.x > 0.0f ? -1.0f : 1.0f, 0.0f, 0.0f);
        else if (e.transform.position.z > 0.0f)
            side = glm::vec3(0.0f, 0.0f, -1.0f);

        SceneObject plaque;
        plaque.transform.position = glm::vec3(e.transform.position.x, height * 0.72f, e.transform.position.z) + side * out;
        plaque.transform.rotation.y = glm::degrees(std::atan2(side.x, side.z));   // its +z face looks along 'side'
        plaque.transform.scale = glm::vec3(0.52f, 0.14f, 0.025f);
        plaque.material.color = glm::vec3(0.035f, 0.035f, 0.04f);
        plaque.material.shininess = 8.0f;
        plaque.frontImage = e.label;             // the exhibit's name and year, if it has a label picture
        pedestals.push_back(plaque);
    }

    return pedestals;
}

} // namespace room

// ============================================================================
//  TODO(A-4): model files (no code)
//
//  Put these files in  assets/models/  with EXACTLY these names
//  (lowercase - Windows doesn't care about case, Mac/Linux do):
//
//      teapot.obj    Utah Teapot
//      bunny.obj     Stanford Bunny
//      dragon.obj    Stanford Dragon
//      suzanne.obj   Blender Suzanne  (Blender: Add > Mesh > Monkey, then File > Export > Wavefront .obj)
//      spot.obj      Spot the cow (Keenan Crane)
//
//  Rules:
//    - Format .obj. Bunny/Dragon come as .ply: open in Blender
//      (File > Import > Stanford PLY) and export as .obj.
//    - Keep each file under ~100,000 triangles (Blender: Decimate modifier).
//      The dragon is ~870k triangles originally - it MUST be decimated.
//    - When exporting from Blender: Forward = -Z, Up = Y, check "Triangulated
//      Mesh" and "Normals"; uncheck "Materials".
//    - Size and position don't matter: the program centers every model and
//      scales it to 1 meter automatically.
//    - Write where each file came from + its license in ASSETS.md.
//
//  Check: run the program. The console prints "OBJ: loaded ...teapot.obj"
//         for every file. A file that is missing shows up as a cube.
// ============================================================================
