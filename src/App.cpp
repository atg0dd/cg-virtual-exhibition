#include "App.h"

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <cmath>
#include <cstdio>

#include "ExhibitData.h"
#include "Gui.h"
#include "ObjLoader.h"
#include "Picking.h"
#include "Procedural.h"
#include "Room.h"
#include "Texture.h"
#include "Timeline.h"

static const int SCR_WIDTH = 1280;
static const int SCR_HEIGHT = 720;

static void keyCallback(GLFWwindow* window, int key, int /*scancode*/, int action, int /*mods*/)
{
    if (action != GLFW_PRESS)
        return;
    if (auto* app = static_cast<App*>(glfwGetWindowUserPointer(window)))
        app->onKey(key);
}

static void mouseButtonCallback(GLFWwindow* window, int button, int action, int /*mods*/)
{
    if (button != GLFW_MOUSE_BUTTON_LEFT || action != GLFW_PRESS)
        return;
    if (auto* app = static_cast<App*>(glfwGetWindowUserPointer(window)))
        app->onMouseClick();
}

bool App::init()
{
    if (!glfwInit())
    {
        std::fprintf(stderr, "Failed to initialize GLFW\n");
        return false;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    m_window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Museum of Computer Graphics History", nullptr, nullptr);
    if (!m_window)
    {
        std::fprintf(stderr, "Failed to create window\n");
        return false;
    }

    glfwMakeContextCurrent(m_window);
    glfwSwapInterval(1);

    if (!gladLoadGL(glfwGetProcAddress))
    {
        std::fprintf(stderr, "Failed to load OpenGL with GLAD\n");
        return false;
    }
    std::printf("OpenGL   : %s\n", glGetString(GL_VERSION));
    std::printf("Renderer : %s\n", glGetString(GL_RENDERER));

    // Our callback first, then ImGui (which chains to it)
    glfwSetWindowUserPointer(m_window, this);
    glfwSetKeyCallback(m_window, keyCallback);
    glfwSetMouseButtonCallback(m_window, mouseButtonCallback);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);

    gui::init(m_window);
    m_guiReady = true;

    m_renderer = std::make_unique<Renderer>();
    loadScene();
    return true;
}

App::~App()
{
    // GL objects must be deleted while the context still exists
    m_meshes.clear();
    m_textures.clear();
    m_floorColor.reset();
    m_floorNormal.reset();
    m_renderer.reset();
    if (m_guiReady)
        gui::shutdown();
    if (m_window)
        glfwDestroyWindow(m_window);
    glfwTerminate();
}

void App::loadScene()
{
    m_scene.room = room::buildRoom();
    m_scene.exhibits = createExhibits();

    // The procedural sculpture stands on the floor in the middle of the room
    Exhibit sculpture;
    sculpture.modelFile = SCULPTURE_MODEL;
    sculpture.transform.position = glm::vec3(0.0f, 0.0f, 0.5f);
    sculpture.transform.scale = glm::vec3(0.7f);
    sculpture.material.rainbow = true;
    sculpture.material.shininess = 64.0f;
    sculpture.info.title = "Twisted Prism";
    sculpture.info.year = 2026;
    sculpture.info.creator = "Generated in code by this project";
    sculpture.info.description =
        "This sculpture is not loaded from a file. Every frame it could be rebuilt from "
        "a few numbers: a polygon is copied up the height, each copy rotated a little "
        "more than the one below. Change the sides, segments, twist and taper in the "
        "Control Panel to generate a new shape.";
    m_scene.exhibits.push_back(sculpture);

    for (Exhibit& e : m_scene.exhibits)
    {
        e.mesh = getMesh(e.modelFile);
        e.texture = getTexture(e.textureFile);
        e.label = getTexture(e.labelFile);
    }

    // Pictures on the walls (Timeline.cpp)
    m_scene.panels = timeline::buildPanels();
    for (WallPanel& panel : m_scene.panels)
        panel.texture = getTexture(panel.imageFile);

    // Wood floor (CC0, ambientCG WoodFloor051). If a file is missing the floor keeps its plain color.
    m_floorColor = std::make_unique<Texture>(ASSET_DIR "textures/wood_floor_color.jpg", true);   // color: sRGB
    m_floorNormal = std::make_unique<Texture>(ASSET_DIR "textures/wood_floor_normal.jpg");
    m_scene.floor.colorMap = m_floorColor.get();
    m_scene.floor.normalMap = m_floorNormal.get();

    m_scene.light.position = glm::vec3(0.0f, room::HEIGHT - 1.2f, 0.0f);
    m_scene.spots.height = room::HEIGHT - 0.3f;
    m_camera = Camera(glm::vec3(0.0f, 1.7f, room::DEPTH * 0.5f - 1.5f));
}

// Loads each model file once. A missing/broken file becomes a cube
// standing on y = 0, so the scene still works before the models arrive.
const Mesh* App::getMesh(const std::string& modelFile)
{
    auto found = m_meshes.find(modelFile);
    if (found != m_meshes.end())
        return found->second.get();

    if (modelFile == SCULPTURE_MODEL)
        return rebuildSculpture();

    std::vector<Vertex> vertices;
    if (modelFile.empty() || !obj::load(ASSET_DIR "models/" + modelFile, vertices))
    {
        std::fprintf(stderr, "Using a placeholder cube for '%s'\n", modelFile.c_str());
        vertices = Mesh::cubeVertices();
    }
    obj::normalize(vertices);

    auto& slot = m_meshes[modelFile];
    slot = std::make_unique<Mesh>(vertices);
    return slot.get();
}

// (Re)generates the sculpture mesh from the current settings and points every
// exhibit that uses it at the new mesh (the old one is deleted).
const Mesh* App::rebuildSculpture()
{
    const SculptureSettings& s = m_scene.sculpture;
    auto& slot = m_meshes[SCULPTURE_MODEL];
    slot = std::make_unique<Mesh>(procedural::twistedPrism(s.sides, s.segments, s.twist, s.taper));

    for (Exhibit& e : m_scene.exhibits)
        if (e.modelFile == SCULPTURE_MODEL)
            e.mesh = slot.get();
    return slot.get();
}

// Loads each image once from assets/textures/. Empty name or missing file -> nullptr
// (the object keeps its plain color).
const Texture* App::getTexture(const std::string& imageFile)
{
    if (imageFile.empty())
        return nullptr;

    auto found = m_textures.find(imageFile);
    if (found == m_textures.end())
        found = m_textures.emplace(imageFile, std::make_unique<Texture>(ASSET_DIR "textures/" + imageFile, true)).first;
    return found->second->valid() ? found->second.get() : nullptr;
}

void App::onMouseClick()
{
    // Not while the mouse turns the camera, and not when clicking on a GUI window
    if (m_looking || gui::wantsMouse())
        return;

    double mouseX = 0.0, mouseY = 0.0;
    int width = 0, height = 0;
    glfwGetCursorPos(m_window, &mouseX, &mouseY);
    glfwGetWindowSize(m_window, &width, &height);   // same units as the cursor position
    if (width <= 0 || height <= 0)
        return;

    const float aspect = static_cast<float>(width) / static_cast<float>(height);
    Ray ray;
    ray.origin = m_camera.position;
    ray.direction = picking::rayDirection(mouseX, mouseY, width, height,
                                          m_camera.projectionMatrix(aspect), m_camera.viewMatrix());

    const int hit = picking::closestHit(ray, m_exhibitBoxes);   // Picking.cpp (teammate C)
    if (hit >= 0 && hit < static_cast<int>(m_scene.exhibits.size()))
        m_selected = hit;
}

void App::onKey(int key)
{
    if (key == GLFW_KEY_ESCAPE)
    {
        if (m_mouseLook)
            m_mouseLook = false;   // first Esc only gives the cursor back
        else
            glfwSetWindowShouldClose(m_window, true);
        return;
    }
    if (gui::wantsKeyboard())   // typing into an ImGui field
        return;

    if (key == GLFW_KEY_M)
        m_mouseLook = !m_mouseLook;
    else if (key == GLFW_KEY_H)
        m_showHelp = !m_showHelp;
    else if (key == GLFW_KEY_TAB)
        m_showUi = !m_showUi;
    else if (key >= GLFW_KEY_1 && key <= GLFW_KEY_9)
    {
        int index = key - GLFW_KEY_1;
        if (index < static_cast<int>(m_scene.exhibits.size()))
            m_selected = index;
    }
}

void App::processInput(float deltaTime)
{
    // Mouse look: always in mouse-look mode (M), or while the right button is held
    // (unless that click started on a GUI window). The cursor is hidden and captured meanwhile.
    const bool rightDown = glfwGetMouseButton(m_window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS;
    const bool wantLook = m_mouseLook || (rightDown && (m_looking || !gui::wantsMouse()));
    if (wantLook && !m_looking)
    {
        m_looking = true;
        glfwSetInputMode(m_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        if (glfwRawMouseMotionSupported())
            glfwSetInputMode(m_window, GLFW_RAW_MOUSE_MOTION, GLFW_TRUE);   // no OS mouse acceleration
        glfwGetCursorPos(m_window, &m_lastX, &m_lastY);
        gui::setMouseEnabled(false);
    }
    else if (!wantLook && m_looking)
    {
        m_looking = false;
        glfwSetInputMode(m_window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
        gui::setMouseEnabled(true);
    }

    if (m_looking)
    {
        double x, y;
        glfwGetCursorPos(m_window, &x, &y);
        m_camera.rotate(static_cast<float>(x - m_lastX), static_cast<float>(y - m_lastY));
        m_lastX = x;
        m_lastY = y;
    }

    if (!gui::wantsKeyboard())
    {
        auto down = [this](int key) { return glfwGetKey(m_window, key) == GLFW_PRESS; };
        const bool fast = down(GLFW_KEY_LEFT_SHIFT);

        if (down(GLFW_KEY_W)) m_camera.move(CameraMove::Forward,  deltaTime, fast);
        if (down(GLFW_KEY_S)) m_camera.move(CameraMove::Backward, deltaTime, fast);
        if (down(GLFW_KEY_A)) m_camera.move(CameraMove::Left,     deltaTime, fast);
        if (down(GLFW_KEY_D)) m_camera.move(CameraMove::Right,    deltaTime, fast);
        if (down(GLFW_KEY_E)) m_camera.move(CameraMove::Up,       deltaTime, fast);
        if (down(GLFW_KEY_Q)) m_camera.move(CameraMove::Down,     deltaTime, fast);

        // Arrow keys turn the head
        const float turn = m_camera.turnSpeed * deltaTime;
        if (down(GLFW_KEY_LEFT))  m_camera.turn(-turn, 0.0f);
        if (down(GLFW_KEY_RIGHT)) m_camera.turn( turn, 0.0f);
        if (down(GLFW_KEY_UP))    m_camera.turn(0.0f,  turn);
        if (down(GLFW_KEY_DOWN))  m_camera.turn(0.0f, -turn);
    }

    // Stay inside the room
    const float margin = 0.3f;
    glm::vec3& p = m_camera.position;
    p.x = glm::clamp(p.x, -room::WIDTH * 0.5f + margin, room::WIDTH * 0.5f - margin);
    p.z = glm::clamp(p.z, -room::DEPTH * 0.5f + margin, room::DEPTH * 0.5f - margin);
    p.y = glm::clamp(p.y, 0.3f, room::HEIGHT - margin);

    // Don't walk through pedestals and exhibits (Collision.cpp, teammate C)
    p = collision::pushOut(p, margin, m_exhibitBoxes);
}

void App::run()
{
    float lastFrame = static_cast<float>(glfwGetTime());

    while (!glfwWindowShouldClose(m_window))
    {
        const float now = static_cast<float>(glfwGetTime());
        const float deltaTime = now - lastFrame;
        lastFrame = now;

        glfwPollEvents();
        processInput(deltaTime);

        // Sculpture: rebuild if its shape changed in the GUI, and turn it like a turntable
        if (m_scene.sculpture.dirty)
        {
            rebuildSculpture();
            m_scene.sculpture.dirty = false;
        }
        for (Exhibit& e : m_scene.exhibits)
            if (e.modelFile == SCULPTURE_MODEL)
                e.transform.rotation.y = std::fmod(e.transform.rotation.y + m_scene.sculpture.spin * deltaTime, 360.0f);

        // Pedestals follow the exhibits, even after they are moved in the GUI
        m_scene.pedestals = room::buildPedestals(m_scene.exhibits);
        m_exhibitBoxes = collision::buildExhibitBoxes(m_scene.exhibits);

        int fbWidth = 0, fbHeight = 0;
        glfwGetFramebufferSize(m_window, &fbWidth, &fbHeight);
        glViewport(0, 0, fbWidth, fbHeight);

        glClearColor(0.10f, 0.10f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        if (fbHeight > 0)   // height is 0 while minimized
        {
            if (m_renderer->draw(m_scene, m_camera, fbWidth, fbHeight, m_selected))
                m_scene.reflectionsDirty = false;   // the reflections were just captured
        }

        gui::beginFrame();
        if (m_showUi)
        {
            gui::drawControlPanel(m_scene, m_camera, m_selected, m_showHelp);
            if (m_selected >= 0 && m_selected < static_cast<int>(m_scene.exhibits.size()))
                gui::drawExhibitInfo(m_scene.exhibits[m_selected]);
            gui::drawHelpWindow(&m_showHelp);
        }
        gui::endFrame();

        glfwSwapBuffers(m_window);
    }
}
