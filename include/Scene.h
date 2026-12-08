#pragma once

// Plain data that describes the exhibition. No OpenGL code lives here:
// the Renderer reads these structs, the Gui edits them, and the teammate
// files (Room.cpp, ExhibitData.cpp) fill them in.

#include <string>
#include <vector>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Mesh;
class Texture;

// Where an object is, how it is turned, and how big it is.
struct Transform
{
    glm::vec3 position{0.0f};
    glm::vec3 rotation{0.0f};   // degrees around the X, Y, Z axes
    glm::vec3 scale{1.0f};

    // Model matrix = Translate * RotateY * RotateX * RotateZ * Scale
    // (read right to left: scale first, then rotate, then move into place)
    glm::mat4 matrix() const
    {
        glm::mat4 m = glm::translate(glm::mat4(1.0f), position);
        m = glm::rotate(m, glm::radians(rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
        m = glm::rotate(m, glm::radians(rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
        m = glm::rotate(m, glm::radians(rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
        return glm::scale(m, scale);
    }
};

// How a surface reacts to light (Phong).
struct Material
{
    glm::vec3 color{0.8f};      // RGB, each 0..1
    float shininess = 32.0f;    // bigger = smaller, sharper highlight (8 = matte, 128 = polished)
    float specular = 1.0f;      // highlight strength: 0 = none (paper, prints), 1 = normal
    bool rainbow = false;       // color computed in the shader from the surface position (ignores 'color')
    float metallic = 0.0f;      // 0 = plastic/paint (white highlight), 1 = metal (highlight takes the color, little diffuse)
    float reflectivity = 0.0f;  // how much of the room it mirrors when facing you (edges reflect more: Fresnel)

    // Triplanar mapping, for textured models WITHOUT texture coordinates: the image is
    // projected along x, y and z and the three are blended by the surface normal.
    // The texture color is multiplied by 'color' (white = as is).
    bool triplanar = false;
    float textureScale = 2.0f;  // copies of the image per unit of the model's own size
};

// Text shown on the exhibit info card.
struct ExhibitInfo
{
    std::string title;
    int year = 0;
    std::string creator;
    std::string description;
};

// One model standing on a pedestal.
struct Exhibit
{
    std::string modelFile;      // file name inside assets/models/, e.g. "teapot.obj"
    Transform transform;        // position = the TOP of the pedestal (models stand on y = 0 of their own space)
    Material material;
    ExhibitInfo info;

    // Optional image wrapped onto the model with the UVs stored in its .obj file,
    // e.g. "spot_texture.png" inside assets/textures/. Empty = plain material color.
    std::string textureFile;

    // Optional picture for the nameplate on its pedestal (name, year), e.g. "label_teapot.png"
    std::string labelFile;

    const Mesh* mesh = nullptr;       // set by App after loading; a placeholder cube if the file is missing
    const Texture* texture = nullptr; // set by App after loading textureFile; nullptr = not used
    const Texture* label = nullptr;   // set by App after loading labelFile; nullptr = not used
};

// A flat picture hanging on a wall: the timeline, signs, labels  (Timeline.cpp, teammate D)
// Drawn as a 1 x 1 square in the XY plane that faces +Z, then
// stretched by transform.scale (x = width, y = height; z is ignored),
// turned by transform.rotation and moved to transform.position (its CENTER).
struct WallPanel
{
    Transform transform;
    std::string imageFile;            // inside assets/textures/, e.g. "timeline.png"
    glm::vec3 color{0.95f};           // used when the image is missing (a plain board)

    const Texture* texture = nullptr; // set by App after loading imageFile
};

// A box drawn with the cube mesh: floor, walls, ceiling, pedestals.
struct SceneObject
{
    Transform transform;
    Material material;
    const Texture* frontImage = nullptr;  // optional picture on the box's +z face (nameplates)
};

// The general room light (shines in every direction, gets weaker with distance)
struct PointLight
{
    glm::vec3 position{0.0f, 3.5f, 0.0f};
    glm::vec3 color{1.0f};
    float intensity = 0.45f;
};

// One spotlight hangs above every exhibit and aims at it automatically.
// These settings are shared by all of them.
struct SpotlightSettings
{
    bool enabled = true;
    glm::vec3 color{1.0f, 0.93f, 0.80f};   // warm halogen white
    float intensity = 1.6f;
    float innerAngle = 14.0f;   // degrees: full brightness inside this cone
    float outerAngle = 22.0f;   // degrees: fades to dark at this edge
    float height = 3.7f;        // lamp height above the floor
    float offset = 1.6f;        // horizontal distance from the exhibit, toward the room center

    // Shadow mapping: each spotlight renders a depth image of the scene from its own
    // point of view; a pixel the lamp can't "see" in that image is in shadow.
    bool shadows = true;
    bool softShadows = true;    // PCF: average 3 x 3 depth tests for a soft edge
    float normalOffset = 0.015f;// meters: test a point pushed slightly off the surface (stops "shadow acne")
};

// Wood texture on the floor. The Renderer finds the floor by its shape
// (the wide box whose top surface is at y = 0), so Room.cpp needs no texture code.
struct FloorStyle
{
    const Texture* colorMap = nullptr;    // loaded by App; nullptr = plain material color
    const Texture* normalMap = nullptr;
    bool useTexture = true;
    bool useNormalMap = true;
    float tileSize = 2.0f;                // meters covered by one copy of the texture
    float normalStrength = 1.0f;          // 0 = flat, 1 = as authored, 2 = exaggerated
};

// Shape of the procedural twisted sculpture. Changing it rebuilds the mesh.
struct SculptureSettings
{
    int sides = 4;
    int segments = 1;
    float twist = 90.0f;        // degrees, bottom to top
    float taper = 0.0f;
    float spin = 12.0f;         // turntable speed, degrees per second
    bool dirty = false;         // set by the GUI when a shape value changed
};

struct Scene
{
    std::vector<SceneObject> room;       // built once by room::buildRoom()
    std::vector<SceneObject> pedestals;  // rebuilt every frame so they follow moved exhibits
    std::vector<Exhibit> exhibits;
    std::vector<WallPanel> panels;       // built once by timeline::buildPanels()

    // Hemisphere ambient: light from above (ceiling, walls) and light bounced up from the
    // wood floor. A surface gets a mix of the two depending on which way it faces.
    glm::vec3 ambient{0.22f};                           // from above; sRGB (~0.035 linear)
    glm::vec3 ambientGround{0.25f, 0.20f, 0.16f};       // from below: warm floor bounce
    // Gamma correction: do the lighting math on LINEAR light values and encode the
    // result for the monitor (sRGB) at the very end. Colors picked in the GUI are sRGB.
    bool gammaCorrection = true;
    // Tone mapping: squeeze any brightness (0..infinity) into the screen's 0..1 range with a
    // smooth curve (ACES), instead of clipping at 1. Exposure scales the light first.
    bool toneMapping = true;
    float exposure = 2.2f;
    // Bloom: light brighter than the threshold bleeds into a soft glow around it
    bool bloom = true;
    float bloomThreshold = 1.0f;
    float bloomStrength = 0.15f;
    float vignette = 0.35f;     // darkening toward the screen corners: 0 = off
    // Reflections: the room is captured into a cube map from the middle (an "environment
    // probe") and shiny exhibits mirror it. Capturing is slow, so it happens once and
    // again only when asked (reflectionsDirty).
    bool reflections = true;
    bool reflectionsDirty = true;
    PointLight light;
    SpotlightSettings spots;
    SculptureSettings sculpture;
    FloorStyle floor;
};

// Exhibit.modelFile value that means "the procedural sculpture" instead of an .obj file
inline constexpr const char* SCULPTURE_MODEL = "procedural:twisted-prism";
