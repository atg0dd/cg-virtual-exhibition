#include "Mesh.h"
#include "Primitives.h"

#include <cstddef>

Mesh::Mesh(const std::vector<Vertex>& vertices)
    : m_count(static_cast<GLsizei>(vertices.size()))
{
    glGenVertexArrays(1, &m_vao);
    glGenBuffers(1, &m_vbo);

    // The VAO records the buffer + attribute layout set up while it is bound
    glBindVertexArray(m_vao);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

    const GLsizei stride = sizeof(Vertex);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)offsetof(Vertex, position));
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (void*)offsetof(Vertex, normal));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (void*)offsetof(Vertex, uv));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);
}

Mesh::~Mesh()
{
    glDeleteVertexArrays(1, &m_vao);
    glDeleteBuffers(1, &m_vbo);
}

void Mesh::draw() const
{
    glBindVertexArray(m_vao);
    glDrawArrays(GL_TRIANGLES, 0, m_count);
}

std::vector<Vertex> Mesh::cubeVertices()
{
    std::vector<Vertex> out;
    out.reserve(primitives::CUBE_VERTEX_COUNT);

    const float* c = primitives::CUBE_VERTICES;
    for (int i = 0; i < primitives::CUBE_VERTEX_COUNT; ++i, c += 6)
    {
        out.push_back({glm::vec3(c[0], c[1], c[2]), glm::vec3(c[3], c[4], c[5]), glm::vec2(0.0f)});
    }
    return out;
}
