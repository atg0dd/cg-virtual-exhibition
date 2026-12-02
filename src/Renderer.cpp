#include "Renderer.h"
#include "Texture.h"

#include <algorithm>
#include <cmath>
#include <string>

namespace {

struct SpotPlacement
{
    glm::vec3 position;
    glm::vec3 direction;   // unit vector
};

// Hang the lamp near the ceiling, a bit toward the room center from the exhibit
// (so it lights the side visitors look at), and aim it at the exhibit's middle.
SpotPlacement placeSpot(const Exhibit& e, const SpotlightSettings& s)
{
    const glm::vec3 base = e.transform.position;

    // Exhibits near the middle of the room are lit from the front (+z, where visitors enter)
    glm::vec2 toCenter = -glm::vec2(base.x, base.z);
    toCenter = (glm::length(toCenter) > 1.5f) ? glm::normalize(toCenter) : glm::vec2(0.0f, 1.0f);

    SpotPlacement p;
    p.position = glm::vec3(base.x + toCenter.x * s.offset, s.height, base.z + toCenter.y * s.offset);

    // Models are normalized to stand on y = 0 with height <= 1, so the middle is ~half the scale up
    const glm::vec3 target = base + glm::vec3(0.0f, 0.5f * e.transform.scale.y, 0.0f);
    p.direction = glm::normalize(target - p.position);
    return p;
}

// The floor is the wide box whose top surface is at y = 0
bool isFloor(const SceneObject& obj)
{
    const float top = obj.transform.position.y + 0.5f * obj.transform.scale.y;
    return std::abs(top) < 0.01f && obj.transform.scale.x > 2.0f && obj.transform.scale.z > 2.0f;
}

} // namespace

Renderer::Renderer()
    : m_shader(SHADER_DIR "basic.vert", SHADER_DIR "basic.frag"),
      m_cube(std::make_unique<Mesh>(Mesh::cubeVertices())),
      m_quad(std::make_unique<Mesh>(Mesh::quadVertices())),
      m_white(std::make_unique<Texture>(255, 255, 255))
{
}

void Renderer::draw(const Scene& scene, const Camera& camera, float aspect, int selectedExhibit)
{
    m_shader.use();

    // Same for every object this frame
    m_shader.setMat4("projection", camera.projectionMatrix(aspect));
    m_shader.setMat4("view", camera.viewMatrix());
    m_shader.setVec3("viewPos", camera.position);
    m_shader.setVec3("ambientColor", scene.ambient);
    m_shader.setVec3("lightPos", scene.light.position);
    m_shader.setVec3("lightColor", scene.light.color * scene.light.intensity);
    setSpotlights(scene);
    setFloor(scene.floor);

    for (const SceneObject& obj : scene.room)
    {
        const bool floor = isFloor(obj);
        m_shader.setFloat("floorTexture", floor && m_floorTextured ? 1.0f : 0.0f);
        m_shader.setFloat("floorNormal", floor && m_floorNormalMapped ? 1.0f : 0.0f);
        drawObject(*m_cube, obj.transform, obj.material, false);
    }
    m_shader.setFloat("floorTexture", 0.0f);
    m_shader.setFloat("floorNormal", 0.0f);

    for (const SceneObject& obj : scene.pedestals)
        drawObject(*m_cube, obj.transform, obj.material, false);

    for (int i = 0; i < static_cast<int>(scene.exhibits.size()); ++i)
    {
        const Exhibit& e = scene.exhibits[i];
        const Mesh& mesh = e.mesh ? *e.mesh : *m_cube;
        drawObject(mesh, e.transform, e.material, i == selectedExhibit, false, e.texture);
    }

    // Wall panels (timeline, signs): matte pictures, visible from the front only
    for (const WallPanel& panel : scene.panels)
    {
        Transform t = panel.transform;
        t.scale.z = 1.0f;   // the quad is flat; z scale has no meaning
        Material matte;
        matte.color = panel.color;
        matte.shininess = 4.0f;
        drawObject(*m_quad, t, matte, false, false, panel.texture);
    }

    // Lamp fixtures: small glowing boxes where the spotlights are
    if (scene.spots.enabled)
    {
        const int count = std::min(static_cast<int>(scene.exhibits.size()), MAX_SPOTS);
        for (int i = 0; i < count; ++i)
        {
            Transform lamp;
            lamp.position = placeSpot(scene.exhibits[i], scene.spots).position;
            lamp.scale = glm::vec3(0.18f, 0.10f, 0.18f);
            Material glow;
            glow.color = scene.spots.color;
            drawObject(*m_cube, lamp, glow, false, true);
        }
    }
}

void Renderer::setSpotlights(const Scene& scene)
{
    const SpotlightSettings& s = scene.spots;
    const int count = s.enabled ? std::min(static_cast<int>(scene.exhibits.size()), MAX_SPOTS) : 0;

    m_shader.setInt("spotCount", count);
    m_shader.setVec3("spotColor", s.color * s.intensity);
    // The shader compares cosines (cheaper than acos per pixel). Bigger angle -> smaller cosine.
    m_shader.setFloat("spotCosInner", std::cos(glm::radians(s.innerAngle)));
    m_shader.setFloat("spotCosOuter", std::cos(glm::radians(std::max(s.outerAngle, s.innerAngle + 0.5f))));

    for (int i = 0; i < count; ++i)
    {
        const SpotPlacement p = placeSpot(scene.exhibits[i], s);
        const std::string idx = "[" + std::to_string(i) + "]";
        m_shader.setVec3("spotPos" + idx, p.position);
        m_shader.setVec3("spotDir" + idx, p.direction);
    }
}

void Renderer::setFloor(const FloorStyle& floor)
{
    // Texture units: 0 = wood color, 1 = wood normal map
    m_floorTextured = floor.useTexture && floor.colorMap && floor.colorMap->valid();
    m_floorNormalMapped = floor.useNormalMap && floor.normalMap && floor.normalMap->valid();

    if (m_floorTextured)
        floor.colorMap->bind(0);
    if (m_floorNormalMapped)
        floor.normalMap->bind(1);

    m_shader.setInt("floorColorMap", 0);
    m_shader.setInt("floorNormalMap", 1);
    m_shader.setInt("albedoMap", 2);   // exhibit / wall panel images (bound per object)
    m_shader.setFloat("floorTile", std::max(floor.tileSize, 0.05f));
    m_shader.setFloat("normalStrength", floor.normalStrength);
}

void Renderer::drawObject(const Mesh& mesh, const Transform& transform, const Material& material,
                          bool highlight, bool emissive, const Texture* texture)
{
    const bool textured = texture && texture->valid();
    (textured ? texture : m_white.get())->bind(2);
    m_shader.setFloat("useAlbedoMap", textured ? 1.0f : 0.0f);

    m_shader.setMat4("model", transform.matrix());
    m_shader.setVec3("objectColor", material.color);
    m_shader.setFloat("shininess", material.shininess);
    m_shader.setFloat("highlight", highlight ? 1.0f : 0.0f);
    m_shader.setFloat("emissive", emissive ? 1.0f : 0.0f);
    m_shader.setFloat("rainbow", material.rainbow ? 1.0f : 0.0f);
    mesh.draw();
}
