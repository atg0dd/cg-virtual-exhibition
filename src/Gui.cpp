#include "Gui.h"

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

namespace gui {

void init(GLFWwindow* window)
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();

    // 'true' = ImGui installs its own GLFW callbacks and chains to ours,
    // so App's key callback must be registered BEFORE this call.
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 410");
}

void shutdown()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void beginFrame()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void endFrame()
{
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

bool wantsMouse()    { return ImGui::GetIO().WantCaptureMouse; }
bool wantsKeyboard() { return ImGui::GetIO().WantCaptureKeyboard; }

void setMouseEnabled(bool enabled)
{
    ImGuiIO& io = ImGui::GetIO();
    if (enabled)
        io.ConfigFlags &= ~ImGuiConfigFlags_NoMouse;
    else
        io.ConfigFlags |= ImGuiConfigFlags_NoMouse;
}

static const char* titleOf(const Exhibit& e)
{
    return e.info.title.empty() ? "(untitled)" : e.info.title.c_str();
}

void drawControlPanel(Scene& scene, Camera& camera, int& selectedExhibit, bool& showHelp)
{
    ImGui::SetNextWindowPos(ImVec2(10, 10), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(330, 0), ImGuiCond_FirstUseEver);
    ImGui::Begin("Control Panel");

    const ImGuiIO& io = ImGui::GetIO();
    ImGui::Text("%.0f FPS (%.2f ms)", io.Framerate, 1000.0f / io.Framerate);

    if (ImGui::CollapsingHeader("Camera", ImGuiTreeNodeFlags_DefaultOpen))
    {
        ImGui::Text("Position  %.2f  %.2f  %.2f", camera.position.x, camera.position.y, camera.position.z);
        ImGui::Text("Yaw %.0f   Pitch %.0f", camera.yaw, camera.pitch);
        ImGui::SliderFloat("FOV", &camera.fov, 30.0f, 90.0f, "%.0f deg");
        ImGui::SliderFloat("Speed", &camera.speed, 0.5f, 10.0f, "%.1f m/s");
        ImGui::SliderFloat("Turn speed", &camera.turnSpeed, 20.0f, 240.0f, "%.0f deg/s");
        ImGui::SliderFloat("Mouse sens.", &camera.sensitivity, 0.02f, 0.5f, "%.2f");
    }

    if (ImGui::CollapsingHeader("Room light", ImGuiTreeNodeFlags_DefaultOpen))
    {
        ImGui::Checkbox("Gamma correction", &scene.gammaCorrection);
        ImGui::SameLine();
        ImGui::Checkbox("Tone mapping", &scene.toneMapping);
        ImGui::SliderFloat("Exposure", &scene.exposure, 0.2f, 5.0f, "%.2f");
        ImGui::Checkbox("Bloom", &scene.bloom);
        if (scene.bloom)
        {
            ImGui::SliderFloat("Bloom threshold", &scene.bloomThreshold, 0.2f, 3.0f, "%.2f");
            ImGui::SliderFloat("Bloom strength", &scene.bloomStrength, 0.0f, 1.0f, "%.2f");
        }
        ImGui::SliderFloat("Vignette", &scene.vignette, 0.0f, 1.0f, "%.2f");
        ImGui::Checkbox("Reflections", &scene.reflections);
        ImGui::SameLine();
        if (ImGui::Button("Update reflections"))
            scene.reflectionsDirty = true;
        ImGui::ColorEdit3("Ambient above", &scene.ambient.x);
        ImGui::ColorEdit3("Ambient below", &scene.ambientGround.x);
        ImGui::DragFloat3("Position##light", &scene.light.position.x, 0.05f);
        ImGui::ColorEdit3("Color##light", &scene.light.color.x);
        ImGui::SliderFloat("Intensity##light", &scene.light.intensity, 0.0f, 3.0f);
    }

    if (ImGui::CollapsingHeader("Spotlights", ImGuiTreeNodeFlags_DefaultOpen))
    {
        SpotlightSettings& s = scene.spots;
        ImGui::Checkbox("On##spots", &s.enabled);
        ImGui::ColorEdit3("Color##spots", &s.color.x);
        ImGui::SliderFloat("Intensity##spots", &s.intensity, 0.0f, 4.0f);
        ImGui::SliderFloat("Inner angle", &s.innerAngle, 2.0f, 45.0f, "%.0f deg");
        ImGui::SliderFloat("Outer angle", &s.outerAngle, 2.0f, 60.0f, "%.0f deg");
        if (s.outerAngle < s.innerAngle)
            s.outerAngle = s.innerAngle;
        ImGui::SliderFloat("Height", &s.height, 1.5f, 4.0f, "%.2f m");
        ImGui::SliderFloat("Offset", &s.offset, 0.0f, 3.0f, "%.2f m");
        ImGui::Checkbox("Shadows", &s.shadows);
        ImGui::SameLine();
        ImGui::Checkbox("Soft (PCF)", &s.softShadows);
        ImGui::SliderFloat("Normal offset", &s.normalOffset, 0.0f, 0.05f, "%.3f m");
    }

    if (ImGui::CollapsingHeader("Floor"))
    {
        FloorStyle& f = scene.floor;
        ImGui::Checkbox("Wood texture", &f.useTexture);
        ImGui::Checkbox("Normal map", &f.useNormalMap);
        ImGui::SliderFloat("Tile size", &f.tileSize, 0.5f, 6.0f, "%.1f m");
        ImGui::SliderFloat("Bumpiness", &f.normalStrength, 0.0f, 3.0f);
    }

    if (ImGui::CollapsingHeader("Exhibits", ImGuiTreeNodeFlags_DefaultOpen) && !scene.exhibits.empty())
    {
        const int count = static_cast<int>(scene.exhibits.size());
        if (selectedExhibit < 0 || selectedExhibit >= count)
            selectedExhibit = 0;

        if (ImGui::BeginCombo("Selected", titleOf(scene.exhibits[selectedExhibit])))
        {
            for (int i = 0; i < count; ++i)
            {
                ImGui::PushID(i);
                if (ImGui::Selectable(titleOf(scene.exhibits[i]), i == selectedExhibit))
                    selectedExhibit = i;
                ImGui::PopID();
            }
            ImGui::EndCombo();
        }

        Exhibit& e = scene.exhibits[selectedExhibit];
        // Moving or turning an exhibit changes what the others reflect: capture again
        if (ImGui::DragFloat3("Position", &e.transform.position.x, 0.05f))
            scene.reflectionsDirty = true;
        if (ImGui::DragFloat3("Rotation", &e.transform.rotation.x, 1.0f, -360.0f, 360.0f, "%.0f"))
            scene.reflectionsDirty = true;

        float size = e.transform.scale.x;   // uniform scale only
        if (ImGui::SliderFloat("Size", &size, 0.1f, 3.0f, "%.2f m"))
            e.transform.scale = glm::vec3(size);

        ImGui::ColorEdit3("Color", &e.material.color.x);
        ImGui::SliderFloat("Shininess", &e.material.shininess, 1.0f, 256.0f, "%.0f", ImGuiSliderFlags_Logarithmic);
        ImGui::SliderFloat("Metallic", &e.material.metallic, 0.0f, 1.0f, "%.2f");
        ImGui::SliderFloat("Reflectivity", &e.material.reflectivity, 0.0f, 1.0f, "%.2f");
        if (e.texture)
        {
            ImGui::Checkbox("Triplanar", &e.material.triplanar);
            if (e.material.triplanar)
            {
                ImGui::SameLine();
                ImGui::SetNextItemWidth(120.0f);
                ImGui::SliderFloat("Texture scale", &e.material.textureScale, 0.25f, 8.0f, "%.2f");
            }
        }
        ImGui::Checkbox("Rainbow", &e.material.rainbow);
    }

    if (ImGui::CollapsingHeader("Sculpture", ImGuiTreeNodeFlags_DefaultOpen))
    {
        SculptureSettings& s = scene.sculpture;
        bool changed = false;
        changed |= ImGui::SliderInt("Sides", &s.sides, 3, 12);
        changed |= ImGui::SliderInt("Segments", &s.segments, 1, 64);
        changed |= ImGui::SliderFloat("Twist", &s.twist, -360.0f, 360.0f, "%.0f deg");
        changed |= ImGui::SliderFloat("Taper", &s.taper, 0.0f, 0.9f, "%.2f");
        if (changed)
            s.dirty = true;
        ImGui::SliderFloat("Spin", &s.spin, -90.0f, 90.0f, "%.0f deg/s");

        // sides * segments quads (2 triangles each) + 2 caps (sides triangles each)
        ImGui::TextDisabled("%d triangles", s.sides * s.segments * 2 + s.sides * 2);
    }

    ImGui::Separator();
    ImGui::Checkbox("Show help (H)", &showHelp);
    ImGui::TextDisabled("Tab hides all UI  |  M = mouse look");

    ImGui::End();
}

} // namespace gui
