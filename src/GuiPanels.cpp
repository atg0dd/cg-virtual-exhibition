// ============================================================================
//  GuiPanels.cpp  -  exhibit info card and help window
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

    // Title
    ImGui::SeparatorText(exhibit.info.title.c_str());

    // Year, creator and the wrapped description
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

    ImGui::BulletText("W A S D  -  walk");

    // Every other control (see App::onKey and App::processInput), then credits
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
