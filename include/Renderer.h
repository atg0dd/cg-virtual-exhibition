#pragma once

#include <memory>

#include "Texture.h"

#include "Camera.h"
#include "Mesh.h"
#include "Scene.h"
#include "Shader.h"

// Draws a Scene from a Camera: sets the per-frame uniforms once,
// then the per-object uniforms (model matrix, material) for each object.
class Renderer
{
public:
    static constexpr int MAX_SPOTS = 8;   // must match MAX_SPOTS in basic.frag

    Renderer();

    void draw(const Scene& scene, const Camera& camera, float aspect, int selectedExhibit);

private:
    void setSpotlights(const Scene& scene);
    void setFloor(const FloorStyle& floor);
    void drawObject(const Mesh& mesh, const Transform& transform, const Material& material,
                    bool highlight, bool emissive = false, const Texture* texture = nullptr);

    Shader m_shader;
    std::unique_ptr<Mesh> m_cube;   // used for floor, walls, ceiling, pedestals, lamps
    std::unique_ptr<Mesh> m_quad;   // used for wall panels (timeline, signs)
    std::unique_ptr<Texture> m_white; // bound to unused sampler units, so none is ever empty
    bool m_floorTextured = false;
    bool m_floorNormalMapped = false;
};
