# Contributions

Each member's work, taken from the commit history (`git log --author=...`).
Teammate tasks were set up by Bayasgalan as task files (a description and a step list,
already wired into the engine); each teammate implemented their file, and every change
went through a pull request and review before merging.

## Bayasgalan Erdenebat - team lead, rendering engine

| Task | Files | PRs |
|---|---|---|
| Repository, CMake build, GLAD loader, OpenGL 4.1 window | `CMakeLists.txt`, `external/glad/`, `src/main.cpp` | #1 |
| Engine architecture: app loop, input, camera, mesh, OBJ loader, shaders, renderer, ImGui control panel | `src/App.cpp`, `Camera`, `Mesh`, `ObjLoader`, `Shader`, `Renderer`, `Gui.cpp`, `include/Scene.h` | #3 |
| Phong lighting, attenuated room light, one spotlight per exhibit | `shaders/basic.*`, `src/Renderer.cpp` | #4 |
| Procedural twisted-prism sculpture with live GUI controls | `src/Procedural.cpp` | #7 |
| Wood floor texture + normal mapping (stb_image) | `src/Texture.cpp`, `shaders/basic.frag` | #7 |
| Arrow-key and mouse-look camera turning | `src/App.cpp`, `src/Camera.cpp` | #7 |
| Exhibit models and asset credits | `assets/models/`, `ASSETS.md` | #6, #10 |
| Interim polish (info card / help sizing, texts) | `src/GuiPanels.cpp`, `src/ExhibitData.cpp` | #9 |
| Final-phase task files and engine hooks (textures on exhibits, wall panels, collision/picking calls) | `src/App.cpp`, `src/Renderer.cpp`, `src/Mesh.cpp`, task files | #11 |
| Shadow mapping for the spotlights (depth map array, 3x3 PCF) | `src/Renderer.cpp`, `shaders/shadow.*`, `shaders/basic.frag` | #14 |
| Gamma correction (linear lighting, sRGB textures) | `src/Texture.cpp`, `src/Renderer.cpp`, `shaders/basic.frag` | #15 |
| ACES tone mapping, metallic materials, track-light fixtures | `shaders/basic.frag`, `src/Renderer.cpp`, `src/Gui.cpp` | #17 |
| Marble and gold exhibit textures with triplanar mapping | `shaders/basic.*`, `src/ExhibitData.cpp`, `assets/textures/` | #19 |
| HDR + 4x MSAA, bloom, vignette, hemisphere ambient, environment-mapped reflections | `src/PostProcess.cpp`, `src/Renderer.cpp`, `shaders/` | #20, #21 |
| Final lighting tuning | `src/App.cpp`, `src/Room.cpp`, `src/ExhibitData.cpp` | #22 |
| Timeline wall, title sign, nameplate text, Spot texture, credits (Enkhjin's task list D-1 to D-5, finished on her branch) | `src/Timeline.cpp`, `tools/make_panels.py`, `ASSETS.md` | #23 |
| Documentation, presentations | `README.md`, `CONTRIBUTIONS.md`, slides | - |

## Baterdene - exhibition hall, interaction

| Task | Files | PRs |
|---|---|---|
| Exhibition hall: 4 walls, ceiling, pedestals that follow the exhibits | `src/Room.cpp` | #5 |
| AABB collision: one box per exhibit, camera pushed out along the shortest side | `src/Collision.cpp` | #13 |
| Ray picking: mouse to world ray (inverse projection/view), slab ray-box test, closest hit | `src/Picking.cpp` | #13 |
| Room look: warm white walls, dark ceiling, baseboards, pedestals sized to their exhibit (collision boxes updated to match) | `src/Room.cpp`, `src/Collision.cpp` | #18 |

## Enkhjin - exhibit content, UI, wall decoration

| Task | Files | PRs |
|---|---|---|
| Exhibit data and history texts for all exhibits | `src/ExhibitData.cpp` | #8 |
| Exhibit info card and help window | `src/GuiPanels.cpp` | #8 |
| Wall artwork on the right wall, nameplates on the pedestals | `src/Room.cpp` | #23 |
