#pragma once

#include <memory>

#include "Texture.h"

#include "Camera.h"
#include "Mesh.h"
#include "PostProcess.h"
#include "Scene.h"
#include "Shader.h"

// Draws a Scene from a Camera: sets the per-frame uniforms once,
// then the per-object uniforms (model matrix, material) for each object.
class Renderer
{
public:
    static constexpr int MAX_SPOTS = 8;   // must match MAX_SPOTS in basic.frag
    static constexpr int SHADOW_SIZE = 1024;   // pixels per side of each spotlight's depth map
    static constexpr int ENV_SIZE = 256;       // pixels per side of each reflection cube map face

    Renderer();
    ~Renderer();

    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    // width, height = the window's framebuffer size in pixels
    // Returns true when it re-captured the reflections this frame (so the caller can clear the request)
    bool draw(const Scene& scene, const Camera& camera, int width, int height, int selectedExhibit);

private:
    void setFrameUniforms(const Scene& scene, bool shadows);
    void captureEnvironment(const Scene& scene);
    void setView(const glm::mat4& view, const glm::mat4& projection, glm::vec3 eye);
    void drawSceneObjects(const Scene& scene, int selectedExhibit);
    void setSpotlights(const Scene& scene);
    void renderShadowMaps(const Scene& scene, int count);
    void drawShadowCasters(const Scene& scene);
    void setFloor(const FloorStyle& floor);
    void drawObject(const Mesh& mesh, const Transform& transform, const Material& material,
                    bool highlight, bool emissive = false, const Texture* texture = nullptr);
    void drawObject(const Mesh& mesh, const glm::mat4& model, const Material& material,
                    bool highlight, bool emissive = false, const Texture* texture = nullptr);
    void drawLamp(glm::vec3 position, glm::vec3 direction, const SpotlightSettings& s);

    Shader m_shader;
    Shader m_shadowShader;      // depth only, for the shadow maps
    PostProcess m_post;         // HDR + MSAA target and the final screen pass

    // One depth image per spotlight, stored as the layers of one array texture
    GLuint m_shadowMaps = 0;    // GL_TEXTURE_2D_ARRAY, MAX_SPOTS layers
    GLuint m_shadowFbo = 0;     // framebuffer that renders into one layer at a time
    glm::mat4 m_spotMatrices[MAX_SPOTS];   // world -> each spotlight's clip space

    // Environment probe: the room seen from its middle, 6 faces of a cube map
    GLuint m_envCube = 0;       // GL_TEXTURE_CUBE_MAP, RGBA16F, with mipmaps (blurrier = rougher)
    GLuint m_envFbo = 0, m_envDepth = 0;
    GLuint m_blackCube = 0;     // bound while capturing, so the shader never reads the map being written
    int m_envLevels = 1;        // number of mipmap levels
    std::unique_ptr<Mesh> m_cube;   // used for floor, walls, ceiling, pedestals, lamps
    std::unique_ptr<Mesh> m_quad;   // used for wall panels (timeline, signs)
    std::unique_ptr<Mesh> m_cylinder; // lamp housings: radius 0.5, y from 0 to 1
    std::unique_ptr<Texture> m_white; // bound to unused sampler units, so none is ever empty
    bool m_gamma = true;        // this frame's Scene::gammaCorrection
    bool m_floorTextured = false;
    bool m_floorNormalMapped = false;
};
