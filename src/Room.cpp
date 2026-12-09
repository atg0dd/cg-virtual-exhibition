// ============================================================================
//  Room.cpp  -  the exhibition hall
//
//  Floor, four walls, ceiling, baseboards, and a pedestal with a nameplate
//  under every exhibit. Everything is a BOX: the Renderer draws each
//  SceneObject as a unit cube (1 x 1 x 1, centered on its position) that is
//      - stretched by   transform.scale    (width, height, depth in meters)
//      - moved to       transform.position (the CENTER of the box)
//
//  Coordinates (meters, see Room.h):
//      x : left (-)  / right (+)      room goes from -WIDTH/2  to +WIDTH/2
//      y : down (-)  / up (+)         floor is y = 0, ceiling is y = HEIGHT
//      z : back (-)  / front (+)      room goes from -DEPTH/2  to +DEPTH/2
//      The camera starts near the FRONT wall looking toward the BACK wall.
//
// ============================================================================

#include "Room.h"

#include <cmath>

namespace room {

std::vector<SceneObject> buildRoom()
{
    std::vector<SceneObject> parts;

    // Floor: a thin box as wide and deep as the room. Its center sits half a
    // thickness below y = 0, so its top surface is exactly at y = 0.
    SceneObject floor;
    floor.transform.position = glm::vec3(0.0f, -WALL_THICKNESS * 0.5f, 0.0f);
    floor.transform.scale    = glm::vec3(WIDTH, WALL_THICKNESS, DEPTH);
    floor.material.color     = glm::vec3(0.55f, 0.38f, 0.24f);   // warm wood brown
    floor.material.shininess = 16.0f;
    parts.push_back(floor);

    // Walls: the back and front walls are thin in z, the left and right walls thin in x.
    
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

    // Ceiling: like the floor, but its bottom surface sits at y = HEIGHT.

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

    // One pedestal under every exhibit, sized to the model on top. It runs every
    // frame, so a pedestal follows its exhibit when it is moved in the GUI.

    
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
