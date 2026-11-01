#pragma once

#include <memory>

#include "Camera.h"
#include "Mesh.h"
#include "Scene.h"
#include "Shader.h"

// Draws a Scene from a Camera: sets the per-frame uniforms once,
// then the per-object uniforms (model matrix, material) for each object.
class Renderer
{
public:
    Renderer();

    void draw(const Scene& scene, const Camera& camera, float aspect, int selectedExhibit);

private:
    void drawObject(const Mesh& mesh, const Transform& transform, const Material& material, bool highlight);

    Shader m_shader;
    std::unique_ptr<Mesh> m_cube;   // used for floor, walls, ceiling, pedestals
};
