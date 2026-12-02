#pragma once

#include <vector>

#include <glad/gl.h>
#include <glm/glm.hpp>

// One corner of a triangle. The layout matches the shader inputs:
// location 0 = position, 1 = normal, 2 = uv (texture coordinates, for later)
struct Vertex
{
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 uv;
};

// Geometry living on the GPU (VAO + VBO). Drawn as a plain triangle list.
class Mesh
{
public:
    explicit Mesh(const std::vector<Vertex>& vertices);
    ~Mesh();

    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;

    void draw() const;
    GLsizei vertexCount() const { return m_count; }

    // Unit cube from -0.5 to 0.5 (from Primitives.h)
    static std::vector<Vertex> cubeVertices();

    // Unit square from -0.5 to 0.5 in the XY plane, facing +Z, UVs 0..1
    // (bottom-left of the image at the bottom-left corner). Used for wall panels.
    static std::vector<Vertex> quadVertices();

private:
    GLuint m_vao = 0;
    GLuint m_vbo = 0;
    GLsizei m_count = 0;
};
