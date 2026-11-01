#pragma once

#include <vector>

#include "Scene.h"

// The exhibition hall. Units are meters. The room is centered on the origin:
//   x from -WIDTH/2 to +WIDTH/2, z from -DEPTH/2 to +DEPTH/2, y from 0 (floor) to HEIGHT.
namespace room {

constexpr float WIDTH = 16.0f;
constexpr float DEPTH = 12.0f;
constexpr float HEIGHT = 4.0f;
constexpr float WALL_THICKNESS = 0.2f;

// Floor, 4 walls, ceiling                         (Room.cpp, teammate A)
std::vector<SceneObject> buildRoom();

// One pedestal under every exhibit                (Room.cpp, teammate A)
std::vector<SceneObject> buildPedestals(const std::vector<Exhibit>& exhibits);

} // namespace room
