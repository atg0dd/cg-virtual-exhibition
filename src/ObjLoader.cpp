#include "ObjLoader.h"

#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>

namespace obj {

// OBJ indices are 1-based; negative ones count back from the end of the list.
// Returns -1 if the index is missing or out of range.
static int resolveIndex(const std::string& text, std::size_t listSize)
{
    if (text.empty())
        return -1;
    int i = std::atoi(text.c_str());
    int resolved = (i > 0) ? i - 1 : static_cast<int>(listSize) + i;
    return (resolved >= 0 && resolved < static_cast<int>(listSize)) ? resolved : -1;
}

struct FaceCorner
{
    int pos = -1, uv = -1, normal = -1;
};

// "7", "7/3", "7//5", "7/3/5"  ->  position / uv / normal indices
static FaceCorner parseCorner(const std::string& token, std::size_t nPos, std::size_t nUv, std::size_t nNormal)
{
    std::string parts[3];
    int part = 0;
    for (char ch : token)
    {
        if (ch == '/') { if (++part > 2) break; }
        else parts[part] += ch;
    }

    FaceCorner c;
    c.pos    = resolveIndex(parts[0], nPos);
    c.uv     = resolveIndex(parts[1], nUv);
    c.normal = resolveIndex(parts[2], nNormal);
    return c;
}

bool load(const std::string& path, std::vector<Vertex>& out)
{
    std::ifstream file(path);
    if (!file)
    {
        std::fprintf(stderr, "OBJ: cannot open %s\n", path.c_str());
        return false;
    }

    std::vector<glm::vec3> positions;
    std::vector<glm::vec3> normals;
    std::vector<glm::vec2> uvs;
    std::vector<int> positionIndexOf;   // for each output vertex: which 'v' it came from
    bool anyMissingNormal = false;

    out.clear();

    std::string line;
    std::vector<FaceCorner> corners;
    while (std::getline(file, line))
    {
        std::istringstream ss(line);
        std::string tag;
        ss >> tag;

        if (tag == "v")
        {
            glm::vec3 p(0.0f);
            ss >> p.x >> p.y >> p.z;
            positions.push_back(p);
        }
        else if (tag == "vt")
        {
            glm::vec2 t(0.0f);
            ss >> t.x >> t.y;
            uvs.push_back(t);
        }
        else if (tag == "vn")
        {
            glm::vec3 n(0.0f);
            ss >> n.x >> n.y >> n.z;
            normals.push_back(n);
        }
        else if (tag == "f")
        {
            corners.clear();
            std::string token;
            while (ss >> token)
            {
                FaceCorner c = parseCorner(token, positions.size(), uvs.size(), normals.size());
                if (c.pos < 0)
                {
                    corners.clear();   // broken face, skip it
                    break;
                }
                corners.push_back(c);
            }

            // Polygon with n corners -> fan of n-2 triangles: (0,1,2), (0,2,3), ...
            for (std::size_t i = 1; i + 1 < corners.size(); ++i)
            {
                const FaceCorner tri[3] = {corners[0], corners[i], corners[i + 1]};
                for (const FaceCorner& c : tri)
                {
                    Vertex v;
                    v.position = positions[c.pos];
                    v.uv       = (c.uv >= 0) ? uvs[c.uv] : glm::vec2(0.0f);
                    v.normal   = (c.normal >= 0) ? normals[c.normal] : glm::vec3(0.0f);
                    if (c.normal < 0)
                        anyMissingNormal = true;
                    out.push_back(v);
                    positionIndexOf.push_back(c.pos);
                }
            }
        }
        // other tags (o, g, s, usemtl, mtllib, ...) are ignored
    }

    if (out.empty())
    {
        std::fprintf(stderr, "OBJ: no triangles in %s\n", path.c_str());
        return false;
    }

    // Missing normals -> smooth normals: add up the face normals of every
    // triangle that touches a position, then normalize. The cross product's
    // length is twice the triangle area, so big triangles count more.
    if (anyMissingNormal)
    {
        std::vector<glm::vec3> accum(positions.size(), glm::vec3(0.0f));
        for (std::size_t t = 0; t < out.size(); t += 3)
        {
            glm::vec3 faceNormal = glm::cross(out[t + 1].position - out[t].position,
                                              out[t + 2].position - out[t].position);
            for (int k = 0; k < 3; ++k)
                accum[positionIndexOf[t + k]] += faceNormal;
        }
        for (std::size_t i = 0; i < out.size(); ++i)
        {
            if (out[i].normal == glm::vec3(0.0f))
            {
                glm::vec3 n = accum[positionIndexOf[i]];
                out[i].normal = (glm::dot(n, n) > 0.0f) ? glm::normalize(n) : glm::vec3(0.0f, 1.0f, 0.0f);
            }
        }
    }

    std::printf("OBJ: loaded %s (%zu triangles)\n", path.c_str(), out.size() / 3);
    return true;
}

void normalize(std::vector<Vertex>& vertices)
{
    if (vertices.empty())
        return;

    glm::vec3 lo = vertices[0].position;
    glm::vec3 hi = vertices[0].position;
    for (const Vertex& v : vertices)
    {
        lo = glm::min(lo, v.position);
        hi = glm::max(hi, v.position);
    }

    const glm::vec3 size = hi - lo;
    const float largest = glm::max(size.x, glm::max(size.y, size.z));
    const float s = (largest > 0.0f) ? 1.0f / largest : 1.0f;
    const glm::vec3 anchor((lo.x + hi.x) * 0.5f, lo.y, (lo.z + hi.z) * 0.5f);  // bottom center

    // Uniform scale, so normals keep their direction and need no change
    for (Vertex& v : vertices)
        v.position = (v.position - anchor) * s;
}

} // namespace obj
