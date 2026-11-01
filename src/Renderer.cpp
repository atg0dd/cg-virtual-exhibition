#include "Renderer.h"

Renderer::Renderer()
    : m_shader(SHADER_DIR "basic.vert", SHADER_DIR "basic.frag"),
      m_cube(std::make_unique<Mesh>(Mesh::cubeVertices()))
{
}

void Renderer::draw(const Scene& scene, const Camera& camera, float aspect, int selectedExhibit)
{
    m_shader.use();

    // Same for every object this frame
    m_shader.setMat4("projection", camera.projectionMatrix(aspect));
    m_shader.setMat4("view", camera.viewMatrix());
    m_shader.setVec3("viewPos", camera.position);
    m_shader.setVec3("lightPos", scene.light.position);
    m_shader.setVec3("lightColor", scene.light.color * scene.light.intensity);

    for (const SceneObject& obj : scene.room)
        drawObject(*m_cube, obj.transform, obj.material, false);

    for (const SceneObject& obj : scene.pedestals)
        drawObject(*m_cube, obj.transform, obj.material, false);

    for (int i = 0; i < static_cast<int>(scene.exhibits.size()); ++i)
    {
        const Exhibit& e = scene.exhibits[i];
        const Mesh& mesh = e.mesh ? *e.mesh : *m_cube;
        drawObject(mesh, e.transform, e.material, i == selectedExhibit);
    }
}

void Renderer::drawObject(const Mesh& mesh, const Transform& transform, const Material& material, bool highlight)
{
    m_shader.setMat4("model", transform.matrix());
    m_shader.setVec3("objectColor", material.color);
    m_shader.setFloat("shininess", material.shininess);
    m_shader.setFloat("highlight", highlight ? 1.0f : 0.0f);
    mesh.draw();
}
