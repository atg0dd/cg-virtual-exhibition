#pragma once

#include <string>
#include <vector>

#include "Mesh.h"

namespace obj {

// Reads a Wavefront .obj file into a flat triangle list.
// Supports v / vt / vn / f (all index styles, negative indices, polygons).
// If the file has no normals, smooth normals are computed.
// Returns false (and prints the reason) if the file can't be read.
bool load(const std::string& path, std::vector<Vertex>& out);

// Centers the model on X/Z, puts its lowest point on y = 0 and scales it
// so its largest side is 1 unit. After this, every model "stands" at its
// origin and Transform.scale means "size in meters".
void normalize(std::vector<Vertex>& vertices);

} // namespace obj
