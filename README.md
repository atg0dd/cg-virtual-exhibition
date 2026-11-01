# Museum of Computer Graphics History

Interactive 3D Virtual Exhibition - Computer Graphics final project (Hanyang University ERICA, 20260-2)

| Bayasgalan | Lead, rendering engine 
| Baterdene | |
| Enkhjin | |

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
| H | help window |
| Tab | hide / show UI |
| Esc | leave mouse-look mode, otherwise quit |

## Code layout
- `src/App.cpp` window, input, main loop · `Camera` · `Mesh` · `ObjLoader` · `Renderer` · `Shader` · `Gui.cpp`
- `include/Scene.h` shared data (Transform, Material, Exhibit, Light)
- Team tasks: `src/Room.cpp` (A), `src/ExhibitData.cpp` + `src/GuiPanels.cpp` (B) - see the TODOs at the top of each file
- Models go in `assets/models/` (see `ASSETS.md`)
