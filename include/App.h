#pragma once

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "Camera.h"
#include "Collision.h"
#include "Mesh.h"
#include "Renderer.h"
#include "Scene.h"
#include "Texture.h"

struct GLFWwindow;

// Owns the window and everything else; runs the main loop.
class App
{
public:
    App() = default;
    ~App();

    App(const App&) = delete;
    App& operator=(const App&) = delete;

    bool init();
    void run();

    void onKey(int key);   // called from the GLFW key callback
    void onMouseClick();   // left button pressed (GLFW mouse button callback)

private:
    void loadScene();
    const Mesh* getMesh(const std::string& modelFile);
    const Mesh* rebuildSculpture();
    const Texture* getTexture(const std::string& imageFile);
    void processInput(float deltaTime);

    GLFWwindow* m_window = nullptr;
    bool m_guiReady = false;

    std::unique_ptr<Renderer> m_renderer;
    std::map<std::string, std::unique_ptr<Mesh>> m_meshes;   // loaded once, shared by exhibits
    std::unique_ptr<Texture> m_floorColor;
    std::unique_ptr<Texture> m_floorNormal;
    std::map<std::string, std::unique_ptr<Texture>> m_textures;   // exhibit + wall panel images

    std::vector<AABB> m_exhibitBoxes;   // collision + picking, rebuilt every frame (boxes[i] = exhibits[i])

    Scene m_scene;
    Camera m_camera;
    int m_selected = 0;

    bool m_showUi = true;
    bool m_showHelp = true;

    bool m_mouseLook = false; // M toggles: mouse turns the camera without holding a button
    bool m_looking = false;   // cursor currently captured (mouse-look mode or right mouse held)
    double m_lastX = 0.0, m_lastY = 0.0;
};
