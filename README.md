# Museum of Computer Graphics History

Interactive 3D Virtual Exhibition - Computer Graphics final project (Hanyang University ERICA, 2026-2)

## Team
| Member | Role | Work |
|---|---|---|
| Bayasgalan Erdenebat | Team lead, rendering engine | Architecture and build setup, shaders and Phong lighting, spotlights, shadow mapping (PCF), gamma correction, first-person camera, OBJ loader, renderer, ImGui control panel, procedural twisted sculpture, normal-mapped wood floor, 3D model assets |
| Baterdene | Exhibition hall & interaction | Walls, ceiling and pedestals (`src/Room.cpp`), AABB collision with the exhibits (`src/Collision.cpp`), mouse ray picking (`src/Picking.cpp`) |
| Enkhjin | Exhibit content & UI | Exhibit data and history texts, exhibit info card, help window (`src/ExhibitData.cpp`, `src/GuiPanels.cpp`) |

## Tech stack
C++, OpenGL 4.1 (core) + GLSL shaders, GLFW, GLAD, GLM, ImGui

## Build
Dependencies (GLFW, GLM, ImGui) download automatically on the first configure.

**macOS / Linux**
```sh
cmake -S . -B build
cmake --build build
./build/exhibition
```

**Windows** (Visual Studio 2022 with "Desktop development with C++", CMake 3.20+)
```sh
cmake -S . -B build
cmake --build build --config Debug
build\Debug\exhibition.exe
```
Or open the folder in Visual Studio (File > Open > Folder), pick `exhibition.exe` as the startup item and press F5.

## Controls
| Key | Action |
|---|---|
| W A S D | walk |
| ← → ↑ ↓ | turn head / look up and down |
| M | mouse-look mode on/off (mouse turns the head, no button needed; Esc also exits) |
| Right mouse (hold) | look around |
| Q / E | down / up |
| Shift | run |
| 1-9 | select exhibit |
| Left click | select the exhibit under the mouse |
| H | help window |
| Tab | hide / show UI |
| Esc | leave mouse-look mode, otherwise quit |

## Code layout
- `src/App.cpp` window, input, main loop · `Camera` · `Mesh` · `ObjLoader` · `Renderer` · `Shader` · `Gui.cpp`
- `include/Scene.h` shared data (Transform, Material, Exhibit, Light)
- Interim team tasks (done): `src/Room.cpp` (A), `src/ExhibitData.cpp` + `src/GuiPanels.cpp` (B)
- Final team tasks - see the TODOs at the top of each file:
  - Baterdene (C): `src/Collision.cpp` (walk into pedestals), `src/Picking.cpp` (left-click an exhibit) - branch `feature/collision`
  - Enkhjin (D): `src/Timeline.cpp` (timeline wall, title sign), Spot texture in `src/ExhibitData.cpp`, `ASSETS.md` - branch `feature/timeline`
- Models go in `assets/models/` (see `ASSETS.md`)
