// ============================================================================
//  GuiPanels.cpp  -  TEAMMATE B: info card + help window
// ============================================================================
//
//  Same branch as ExhibitData.cpp (feature/exhibit-content).
//  Do TODO(B-1) in ExhibitData.cpp first, so you have text to display.
//
//  ImGui in 30 seconds - each call adds one line/widget to the current window:
//      ImGui::Begin("Window title");  ...widgets...  ImGui::End();
//      ImGui::Text("Year: %d", 1975);              // printf-style: %d int, %s text, %.2f float
//      ImGui::TextWrapped("%s", longText.c_str()); // wraps at the window edge
//      ImGui::TextDisabled("grey text");
//      ImGui::SeparatorText("Section title");      // line with a title
//      ImGui::Separator();                         // plain line
//      ImGui::BulletText("a bullet point");
//  std::string must be passed as  .c_str()  to %s.
//
//  Live demo of every widget: temporarily add  ImGui::ShowDemoWindow();
//  in drawHelpWindow, run, and browse it. Remove it afterwards.
// ============================================================================

#include "Gui.h"

#include <imgui.h>

#include <cfloat>

namespace gui {

// Shown for the exhibit currently selected (keys 1..5 or the Control Panel)
void drawExhibitInfo(const Exhibit& exhibit)
{
    // Always pinned to the bottom-right corner; it grows upward with longer text
    const ImGuiViewport* vp = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(ImVec2(vp->WorkPos.x + vp->WorkSize.x - 10.0f, vp->WorkPos.y + vp->WorkSize.y - 10.0f),
                            ImGuiCond_Always, ImVec2(1.0f, 1.0f));
    // Fixed width, height grows with the text (an old imgui.ini can't shrink it)
    ImGui::SetNextWindowSizeConstraints(ImVec2(380, 0), ImVec2(380, FLT_MAX));
    ImGui::Begin("Exhibit", nullptr, ImGuiWindowFlags_AlwaysAutoResize);

    // EXAMPLE (done for you): the title
    ImGui::SeparatorText(exhibit.info.title.c_str());

    // ---------------------------------------------------------------------
    // TODO(B-2): show the rest of the exhibit's info.
    //     - year and creator on one line each, e.g.  "1975  -  Martin Newell, ..."
    //       (exhibit.info.year is an int -> %d,  creator is a std::string -> %s + .c_str())
    //     - an empty line:            ImGui::Spacing();
    //     - the description, wrapped: ImGui::TextWrapped(...)
    //     - Bonus: a grey line at the bottom with the model file name
    //       (exhibit.modelFile) and how to select others: "Press 1-5 to switch"
    //
    // Check: press 1..5, the card changes and long text wraps nicely.
    // ---------------------------------------------------------------------
    if (exhibit.info.year > 0)
        ImGui::Text("Year: %d", exhibit.info.year);
    else
        ImGui::Text("Year: unknown");
    ImGui::Text("Creator: %s", exhibit.info.creator.c_str());

    ImGui::Spacing();
    ImGui::Separator();

    ImGui::TextWrapped("%s", exhibit.info.description.c_str());

    ImGui::Separator();
    ImGui::TextDisabled("Model: %s", exhibit.modelFile.c_str());
    ImGui::TextDisabled("Press 1-6 to switch exhibits");


    ImGui::End();
}

// Toggled with H, or the checkbox in the Control Panel
void drawHelpWindow(bool* open)
{
    if (!*open)
        return;

    ImGui::SetNextWindowPos(ImVec2(350, 10), ImGuiCond_FirstUseEver);
    ImGui::Begin("Help", open, ImGuiWindowFlags_AlwaysAutoResize);   // passing 'open' adds an [x] close button

    ImGui::SeparatorText("Controls");

    // EXAMPLE (done for you): first control
    ImGui::BulletText("W A S D  -  walk");

    // ---------------------------------------------------------------------
    // TODO(B-3): list ALL the other controls. Find them yourself in
    //     src/App.cpp  ->  functions  App::onKey  and  App::processInput
    //     (look for GLFW_KEY_... and GLFW_MOUSE_BUTTON_...).
    //     There are: looking around, up/down, running, selecting exhibits,
    //     help, hiding the UI, quitting.
    //
    //     Then add a second section  ImGui::SeparatorText("About")
    //     with the project name, course, and the 3 team members.
    //
    // Check: press H to hide/show the window; every listed key really works.
    // ---------------------------------------------------------------------
    ImGui::BulletText("Arrow keys  -  Turn / look up and down");
    ImGui::BulletText("M  -  Mouse-look mode on / off");
    ImGui::BulletText("E / Q  -  Move up / down");
    ImGui::BulletText("Left Shift  -  Run");
    ImGui::BulletText("Right Mouse Button + Mouse  -  Look around");
    ImGui::BulletText("1 - 6  -  Select an exhibit");
    ImGui::BulletText("H  -  Show / hide Help window");
    ImGui::BulletText("Tab  -  Show / hide UI");
    ImGui::BulletText("Esc  -  Leave mouse-look, otherwise quit");

    ImGui::SeparatorText("About");

    ImGui::TextWrapped("Museum of Computer Graphics History");
    ImGui::Text("Course: Computer Graphics");

    ImGui::Spacing();
    ImGui::TextWrapped("Team Members:");
    ImGui::BulletText("Bayasgalan");
    ImGui::BulletText("Bat-Erdene");
    ImGui::BulletText("Enkhjin");


    ImGui::End();
}

} // namespace gui
