#pragma once

#include "Camera.h"
#include "Scene.h"

struct GLFWwindow;

// ImGui user interface.
//   Gui.cpp       - setup + control panel (core)
//   GuiPanels.cpp - exhibit info card + help window (teammate B)
namespace gui {

void init(GLFWwindow* window);
void shutdown();
void beginFrame();
void endFrame();

// True while the mouse/keyboard is being used by an ImGui window,
// so the camera should ignore it.
bool wantsMouse();
bool wantsKeyboard();

// Off while the mouse turns the camera, so the hidden cursor can't click GUI windows
void setMouseEnabled(bool enabled);

// FPS, camera, light, exhibit selection + transform/material editing
void drawControlPanel(Scene& scene, Camera& camera, int& selectedExhibit, bool& showHelp);

// --- GuiPanels.cpp (teammate B) ---
void drawExhibitInfo(const Exhibit& exhibit);
void drawHelpWindow(bool* open);

} // namespace gui
