#include "Renderer.h"
#include "Procedural.h"
#include "Room.h"
#include "Texture.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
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
// sRGB color (what you pick in a color editor) -> linear light value.
// The exact sRGB curve is close to the power 2.2.
glm::vec3 toLinear(const glm::vec3& c, bool gamma)
{
    return gamma ? glm::pow(glm::max(c, glm::vec3(0.0f)), glm::vec3(2.2f)) : c;
}

bool isFloor(const SceneObject& obj)
{
    const float top = obj.transform.position.y + 0.5f * obj.transform.scale.y;
    return std::abs(top) < 0.01f && obj.transform.scale.x > 2.0f && obj.transform.scale.z > 2.0f;
}

} // namespace

Renderer::Renderer()
    : m_shader(SHADER_DIR "basic.vert", SHADER_DIR "basic.frag"),
      m_shadowShader(SHADER_DIR "shadow.vert", SHADER_DIR "shadow.frag"),
      m_cube(std::make_unique<Mesh>(Mesh::cubeVertices())),
      m_quad(std::make_unique<Mesh>(Mesh::quadVertices())),
      m_cylinder(std::make_unique<Mesh>(procedural::twistedPrism(20, 1, 0.0f, 0.0f))),
      m_white(std::make_unique<Texture>(255, 255, 255))
{
    // Depth texture array: layer i = what spotlight i sees (only depth, no color)
    glGenTextures(1, &m_shadowMaps);
    glBindTexture(GL_TEXTURE_2D_ARRAY, m_shadowMaps);
    glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, GL_DEPTH_COMPONENT24, SHADOW_SIZE, SHADOW_SIZE, MAX_SPOTS,
                 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
    // Linear filtering + compare mode = the GPU does the depth test itself and blends the
    // results of the 4 nearest texels (free 2x2 smoothing, "hardware PCF")
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_COMPARE_FUNC, GL_LEQUAL);
    // Outside the map = depth 1.0 (farthest) = never in shadow
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    const float border[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    glTexParameterfv(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_BORDER_COLOR, border);

    glGenFramebuffers(1, &m_shadowFbo);
    glBindFramebuffer(GL_FRAMEBUFFER, m_shadowFbo);
    glFramebufferTextureLayer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, m_shadowMaps, 0, 0);
    glDrawBuffer(GL_NONE);   // no color output
    glReadBuffer(GL_NONE);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::fprintf(stderr, "Shadow framebuffer is incomplete\n");
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    for (glm::mat4& m : m_spotMatrices)
        m = glm::mat4(1.0f);

    // Reflection cube map: 6 square HDR faces + mipmaps, rendered into through one framebuffer
    glEnable(GL_TEXTURE_CUBE_MAP_SEAMLESS);   // blend across face edges when filtering
    glGenTextures(1, &m_envCube);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_envCube);
    for (int face = 0; face < 6; ++face)
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + face, 0, GL_RGBA16F, ENV_SIZE, ENV_SIZE, 0, GL_RGBA, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    for (GLenum wrap : {GL_TEXTURE_WRAP_S, GL_TEXTURE_WRAP_T, GL_TEXTURE_WRAP_R})
        glTexParameteri(GL_TEXTURE_CUBE_MAP, wrap, GL_CLAMP_TO_EDGE);
    glGenerateMipmap(GL_TEXTURE_CUBE_MAP);
    for (int s = ENV_SIZE; s > 1; s /= 2)
        ++m_envLevels;

    glGenRenderbuffers(1, &m_envDepth);
    glBindRenderbuffer(GL_RENDERBUFFER, m_envDepth);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, ENV_SIZE, ENV_SIZE);
    glGenFramebuffers(1, &m_envFbo);
    glBindFramebuffer(GL_FRAMEBUFFER, m_envFbo);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, m_envDepth);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_CUBE_MAP_POSITIVE_X, m_envCube, 0);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::fprintf(stderr, "Reflection framebuffer is incomplete\n");
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    const unsigned char black[3] = {0, 0, 0};
    glGenTextures(1, &m_blackCube);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_blackCube);
    for (int face = 0; face < 6; ++face)
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + face, 0, GL_RGB8, 1, 1, 0, GL_RGB, GL_UNSIGNED_BYTE, black);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
}

Renderer::~Renderer()
{
    glDeleteFramebuffers(1, &m_shadowFbo);
    glDeleteTextures(1, &m_shadowMaps);
    glDeleteFramebuffers(1, &m_envFbo);
    glDeleteRenderbuffers(1, &m_envDepth);
    glDeleteTextures(1, &m_envCube);
    glDeleteTextures(1, &m_blackCube);
}

bool Renderer::draw(const Scene& scene, const Camera& camera, int width, int height, int selectedExhibit)
{
    const float aspect = static_cast<float>(width) / static_cast<float>(height);
    const int spotCount = scene.spots.enabled ? std::min(static_cast<int>(scene.exhibits.size()), MAX_SPOTS) : 0;
    const bool shadows = scene.spots.shadows && spotCount > 0;

    // Pass 1: one depth image per spotlight
    if (shadows)
        renderShadowMaps(scene, spotCount);

    // Lights, floor, shadow maps: the same for every view drawn this frame
    setFrameUniforms(scene, shadows);

    // Reflections: (re)capture the room into the cube map when asked
    const bool recapture = scene.reflections && scene.reflectionsDirty;
    if (recapture)
        captureEnvironment(scene);
    glActiveTexture(GL_TEXTURE4);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_envCube);
    m_shader.use();
    m_shader.setInt("envMap", 4);
    m_shader.setFloat("reflectionsOn", scene.reflections ? 1.0f : 0.0f);
    m_shader.setFloat("envMaxLod", static_cast<float>(m_envLevels - 1));

    // Pass 2: the camera view, which reads those depth images, into the HDR target
    m_post.begin(width, height);
    setView(camera.viewMatrix(), camera.projectionMatrix(aspect), camera.position);
    drawSceneObjects(scene, selectedExhibit);

    // Pass 3: HDR image -> screen (exposure, bloom, tone mapping, vignette, gamma)
    m_post.end(scene);
    return recapture;
}

// Draws the room 6 times from one point in its middle, looking along +x, -x, +y, -y, +z, -z
// with a 90 degree field of view: together the 6 square images cover every direction.
// (The 'up' vectors follow the cube map convention, which stores faces upside down.)
void Renderer::captureEnvironment(const Scene& scene)
{
    const glm::vec3 probe(0.0f, 1.6f, 0.0f);
    const glm::vec3 dirs[6] = {{1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}, {0, 0, 1}, {0, 0, -1}};
    const glm::vec3 ups[6]  = {{0, -1, 0}, {0, -1, 0}, {0, 0, 1}, {0, 0, -1}, {0, -1, 0}, {0, -1, 0}};
    const glm::mat4 projection = glm::perspective(glm::radians(90.0f), 1.0f, 0.05f, 30.0f);

    GLint viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);

    // The shader must not read the cube map it is writing into: reflections off, black map bound
    m_shader.use();
    m_shader.setFloat("reflectionsOn", 0.0f);
    glActiveTexture(GL_TEXTURE4);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_blackCube);
    m_shader.setInt("envMap", 4);

    glBindFramebuffer(GL_FRAMEBUFFER, m_envFbo);
    glViewport(0, 0, ENV_SIZE, ENV_SIZE);
    glDisable(GL_CULL_FACE);   // the cube map convention mirrors each image, which flips triangle winding
    for (int face = 0; face < 6; ++face)
    {
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_CUBE_MAP_POSITIVE_X + face, m_envCube, 0);
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        setView(glm::lookAt(probe, probe + dirs[face], ups[face]), projection, probe);
        drawSceneObjects(scene, -1);
    }
    glEnable(GL_CULL_FACE);

    // Smaller, blurrier copies: rough surfaces read these for a soft reflection
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_envCube);
    glGenerateMipmap(GL_TEXTURE_CUBE_MAP);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
}

void Renderer::setFrameUniforms(const Scene& scene, bool shadows)
{
    m_shader.use();
    m_gamma = scene.gammaCorrection;
    m_shader.setFloat("gammaOn", m_gamma ? 1.0f : 0.0f);
    m_shader.setVec3("ambientColor", toLinear(scene.ambient, m_gamma));
    m_shader.setVec3("ambientGround", toLinear(scene.ambientGround, m_gamma));
    m_shader.setVec3("lightPos", scene.light.position);
    m_shader.setVec3("lightColor", toLinear(scene.light.color, m_gamma) * scene.light.intensity);
    setSpotlights(scene);
    setFloor(scene.floor);

    glActiveTexture(GL_TEXTURE3);
    glBindTexture(GL_TEXTURE_2D_ARRAY, m_shadowMaps);
    m_shader.setInt("shadowMaps", 3);
    m_shader.setFloat("shadowsOn", shadows ? 1.0f : 0.0f);
    m_shader.setFloat("softShadows", scene.spots.softShadows ? 1.0f : 0.0f);
    m_shader.setFloat("normalOffset", scene.spots.normalOffset);
}

void Renderer::setView(const glm::mat4& view, const glm::mat4& projection, glm::vec3 eye)
{
    m_shader.use();
    m_shader.setMat4("projection", projection);
    m_shader.setMat4("view", view);
    m_shader.setVec3("viewPos", eye);
}

// Room, pedestals, exhibits, wall panels and lamps, with the current view and frame uniforms
void Renderer::drawSceneObjects(const Scene& scene, int selectedExhibit)
{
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
    {
        drawObject(*m_cube, obj.transform, obj.material, false);
        if (obj.frontImage)
        {
            // The picture is a 1 x 1 quad facing +z: push it just past the box's front face
            // (z = 0.5 in the box's own space) and let the box's scale stretch it to size.
            const glm::mat4 model = glm::translate(obj.transform.matrix(), glm::vec3(0.0f, 0.0f, 0.55f));
            Material print;
            print.color = glm::vec3(1.0f);
            print.shininess = 4.0f;
            print.specular = 0.05f;
            drawObject(*m_quad, model, print, false, false, obj.frontImage);
        }
    }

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
        matte.specular = 0.05f;   // printed paper: almost no glare, so the text stays readable
        drawObject(*m_quad, t, matte, false, false, panel.texture);
    }

    // Lamp fixtures: a track-light head where each spotlight is, aimed at its exhibit
    const int lampCount = std::min(static_cast<int>(scene.exhibits.size()), MAX_SPOTS);
    for (int i = 0; i < lampCount; ++i)
    {
        const SpotPlacement p = placeSpot(scene.exhibits[i], scene.spots);
        drawLamp(p.position, p.direction, scene.spots);
    }
}

void Renderer::setSpotlights(const Scene& scene)
{
    const SpotlightSettings& s = scene.spots;
    const int count = s.enabled ? std::min(static_cast<int>(scene.exhibits.size()), MAX_SPOTS) : 0;

    m_shader.setInt("spotCount", count);
    m_shader.setVec3("spotColor", toLinear(s.color, m_gamma) * s.intensity);
    // The shader compares cosines (cheaper than acos per pixel). Bigger angle -> smaller cosine.
    m_shader.setFloat("spotCosInner", std::cos(glm::radians(s.innerAngle)));
    m_shader.setFloat("spotCosOuter", std::cos(glm::radians(std::max(s.outerAngle, s.innerAngle + 0.5f))));

    for (int i = 0; i < count; ++i)
    {
        const SpotPlacement p = placeSpot(scene.exhibits[i], s);
        const std::string idx = "[" + std::to_string(i) + "]";
        m_shader.setVec3("spotPos" + idx, p.position);
        m_shader.setVec3("spotDir" + idx, p.direction);
        m_shader.setMat4("spotMatrix" + idx, m_spotMatrices[i]);
    }
}

// The spotlight as a camera: placed at the lamp, looking along its axis, with a
// field of view a bit wider than the light cone so everything it lights is in the image.
static glm::mat4 spotMatrix(const SpotPlacement& p, const SpotlightSettings& s)
{
    const glm::vec3 up = (std::abs(p.direction.y) > 0.99f) ? glm::vec3(1.0f, 0.0f, 0.0f) : glm::vec3(0.0f, 1.0f, 0.0f);
    const glm::mat4 view = glm::lookAt(p.position, p.position + p.direction, up);
    const float fov = std::min(2.0f * std::max(s.outerAngle, s.innerAngle) + 10.0f, 170.0f);
    const glm::mat4 projection = glm::perspective(glm::radians(fov), 1.0f, 0.1f, 15.0f);
    return projection * view;
}

void Renderer::renderShadowMaps(const Scene& scene, int count)
{
    // The main pass's viewport is restored at the end
    GLint viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);

    glBindFramebuffer(GL_FRAMEBUFFER, m_shadowFbo);
    glViewport(0, 0, SHADOW_SIZE, SHADOW_SIZE);

    // Push the stored depths slightly away from the lamp, so a surface doesn't
    // shadow itself because of rounding ("shadow acne"). Bigger on steep slopes.
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(2.0f, 4.0f);
    // Some models are open (no bottom) or wound inconsistently: draw both sides
    glDisable(GL_CULL_FACE);

    m_shadowShader.use();
    for (int i = 0; i < count; ++i)
    {
        m_spotMatrices[i] = spotMatrix(placeSpot(scene.exhibits[i], scene.spots), scene.spots);

        glFramebufferTextureLayer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, m_shadowMaps, 0, i);
        glClear(GL_DEPTH_BUFFER_BIT);
        m_shadowShader.setMat4("lightMatrix", m_spotMatrices[i]);
        drawShadowCasters(scene);
    }

    glEnable(GL_CULL_FACE);
    glDisable(GL_POLYGON_OFFSET_FILL);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
}

// Everything that can block light. Not the lamp boxes (the light starts inside them)
// and not the ceiling (above every lamp, so it can't block anything).
void Renderer::drawShadowCasters(const Scene& scene)
{
    for (const SceneObject& obj : scene.room)
    {
        const float bottom = obj.transform.position.y - 0.5f * obj.transform.scale.y;
        if (bottom >= scene.spots.height - 0.01f)
            continue;
        m_shadowShader.setMat4("model", obj.transform.matrix());
        m_cube->draw();
    }
    for (const SceneObject& obj : scene.pedestals)
    {
        m_shadowShader.setMat4("model", obj.transform.matrix());
        m_cube->draw();
    }
    for (const Exhibit& e : scene.exhibits)
    {
        m_shadowShader.setMat4("model", e.transform.matrix());
        (e.mesh ? *e.mesh : *m_cube).draw();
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

// Model matrix that stands the unit cylinder (y from 0 to 1) along 'axis', with its
// base at 'base', 'length' long and 'radius' wide. The columns are where the
// cylinder's own x, y and z axes end up in the world.
static glm::mat4 alongAxis(glm::vec3 base, glm::vec3 axis, float length, float radius)
{
    const glm::vec3 y = glm::normalize(axis);
    const glm::vec3 helper = (std::abs(y.y) < 0.99f) ? glm::vec3(0.0f, 1.0f, 0.0f) : glm::vec3(1.0f, 0.0f, 0.0f);
    const glm::vec3 x = glm::normalize(glm::cross(helper, y));
    const glm::vec3 z = glm::cross(x, y);
    glm::mat4 m(1.0f);
    m[0] = glm::vec4(x * (2.0f * radius), 0.0f);
    m[1] = glm::vec4(y * length, 0.0f);
    m[2] = glm::vec4(z * (2.0f * radius), 0.0f);
    m[3] = glm::vec4(base, 1.0f);
    return m;
}

// Black cylinder housing behind the light point, a glowing lens at its front
// (only while the spotlights are on), and a thin stem up to the ceiling.
void Renderer::drawLamp(glm::vec3 position, glm::vec3 direction, const SpotlightSettings& s)
{
    const float length = 0.24f;
    Material housing;
    housing.color = glm::vec3(0.05f);
    housing.shininess = 48.0f;

    // Housing: from just behind the lens back along -direction
    drawObject(*m_cylinder, alongAxis(position + direction * 0.02f, -direction, length, 0.075f), housing, false);

    // Lens: a thin disc slightly in front of the housing
    Material lens;
    lens.color = s.enabled ? s.color : glm::vec3(0.15f);
    drawObject(*m_cylinder, alongAxis(position + direction * 0.03f, -direction, 0.012f, 0.06f), lens, false, s.enabled);

    // Stem: from the back of the housing straight up to the ceiling
    const glm::vec3 back = position - direction * length;
    if (back.y < room::HEIGHT)
        drawObject(*m_cylinder, alongAxis(back, glm::vec3(0.0f, 1.0f, 0.0f), room::HEIGHT - back.y, 0.012f), housing, false);
}

void Renderer::drawObject(const Mesh& mesh, const Transform& transform, const Material& material,
                          bool highlight, bool emissive, const Texture* texture)
{
    drawObject(mesh, transform.matrix(), material, highlight, emissive, texture);
}

void Renderer::drawObject(const Mesh& mesh, const glm::mat4& model, const Material& material,
                          bool highlight, bool emissive, const Texture* texture)
{
    const bool textured = texture && texture->valid();
    (textured ? texture : m_white.get())->bind(2);
    m_shader.setFloat("useAlbedoMap", textured ? 1.0f : 0.0f);

    m_shader.setMat4("model", model);
    m_shader.setVec3("objectColor", toLinear(material.color, m_gamma));
    m_shader.setFloat("shininess", material.shininess);
    m_shader.setFloat("highlight", highlight ? 1.0f : 0.0f);
    m_shader.setFloat("emissive", emissive ? 1.0f : 0.0f);
    m_shader.setFloat("rainbow", material.rainbow ? 1.0f : 0.0f);
    m_shader.setFloat("metallic", material.metallic);
    m_shader.setFloat("specularStrength", material.specular);
    m_shader.setFloat("reflectivity", material.reflectivity);
    m_shader.setFloat("triplanar", material.triplanar ? 1.0f : 0.0f);
    m_shader.setFloat("textureScale", material.textureScale);
    mesh.draw();
}
