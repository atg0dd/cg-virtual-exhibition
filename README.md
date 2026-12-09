# Museum of Computer Graphics History

Interactive 3D Virtual Exhibition - Computer Graphics final project (Hanyang University ERICA, 2026-2)

![The exhibition hall, rendered in real time by our OpenGL engine](docs/screenshot.jpg)

## Team
| Member | Role | Work |
|---|---|---|
| Bayasgalan Erdenebat | Team lead, rendering engine | Architecture and build setup, shaders and Phong lighting, spotlights, shadow mapping (PCF), gamma correction, HDR + MSAA, bloom, tone mapping, environment-mapped reflections, triplanar textures, first-person camera, OBJ loader, renderer, ImGui control panel, procedural twisted sculpture, normal-mapped wood floor, timeline wall, 3D model assets |
| Baterdene | Exhibition hall & interaction | Walls, ceiling and pedestals (`src/Room.cpp`), AABB collision with the exhibits (`src/Collision.cpp`), mouse ray picking (`src/Picking.cpp`) |
| Enkhjin | Exhibit content & UI | Exhibit data and history texts, exhibit info card, help window, wall artwork, pedestal nameplates (`src/ExhibitData.cpp`, `src/GuiPanels.cpp`, `src/Room.cpp`) |

## Tech stack
C++, OpenGL 4.1 (core) + GLSL shaders, GLFW, GLAD, GLM, ImGui

## Features
**Basics (course requirements)**
| Requirement | How |
|---|---|
| Closed exhibition space | Floor, 4 walls, ceiling built from boxes (`src/Room.cpp`) |
| At least 5 objects | Utah Teapot, Stanford Bunny, Stanford Dragon (1996), Blender Suzanne, Spot the Cow + a procedural sculpture, each on a pedestal |
| Material / texture | Phong material per object (color, shininess, metallic); wood floor texture; image textures on exhibits (UV or triplanar) and wall panels |
| Lighting | Hemisphere ambient (ceiling above, warm floor bounce below) + attenuated room point light + one spotlight per exhibit (soft cone edge with smoothstep) |
| Camera / object control / UI | First-person camera, exhibit selection (keys or mouse click), move/rotate/scale/recolor exhibits and edit all lights in an ImGui control panel, info card and help window |

**Advanced**
| Feature | Category | Where |
|---|---|---|
| Shadow mapping with PCF | Rendering | One depth map per spotlight in a texture array, 3x3 PCF, polygon + normal offset against acne (`src/Renderer.cpp`, `shaders/shadow.*`, `shaders/basic.frag`) |
| Normal mapping | Rendering | Wood floor, tangent-space normal map (`shaders/basic.frag`) |
| Procedural geometry | Geometry | Twisted prism rebuilt live from sides / segments / twist / taper (`src/Procedural.cpp`) |
| Collision detection | Acceleration | AABB per exhibit, camera pushed out along the axis of least overlap (`src/Collision.cpp`) |
| Ray picking | Interaction | Mouse ray via inverse projection/view, slab ray-AABB test (`src/Picking.cpp`) |
| Gamma correction | Rendering | Lighting in linear space, sRGB textures, output encoded with 1/2.2 (`shaders/basic.frag`) |
| HDR rendering + MSAA | Rendering | Scene drawn into a 4x multisampled RGBA16F framebuffer, resolved and composited in a final pass (`src/PostProcess.cpp`) |
| Tone mapping | Rendering | ACES filmic curve with an exposure setting, so bright spots roll off instead of clipping (`shaders/composite.frag`) |
| Bloom | Rendering | Bright pass + separable Gaussian blur at half size, ping-pong buffers (`shaders/bright.frag`, `shaders/blur.frag`) |
| Environment mapping | Rendering | Room captured into a cube map from its middle; gold dragon and porcelain teapot reflect it with Fresnel, rougher = blurrier mip level (`src/Renderer.cpp`, `shaders/basic.frag`) |
| Triplanar texture mapping | Rendering | Textures on models without UVs (marble bunny and Suzanne, gold dragon): 3 planar projections in model space blended by the normal (`shaders/basic.frag`) |

Shadows (and PCF), the floor normal map, gamma correction, tone mapping, bloom, reflections and triplanar mapping can each be switched off in the control panel to compare before/after.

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
| Path | What it does |
|---|---|
| `src/App.cpp` | Window, input, main loop |
| `src/Camera.cpp` | First-person camera, view and projection matrices |
| `src/ObjLoader.cpp`, `src/Mesh.cpp`, `src/Procedural.cpp` | OBJ loading, GPU buffers, the procedural sculpture |
| `src/Renderer.cpp` | Shadow pass, reflection cube map capture, main pass |
| `src/PostProcess.cpp` | HDR + MSAA framebuffer, bloom, tone mapping and final composite |
| `src/Room.cpp`, `src/Timeline.cpp` | Walls, ceiling, pedestals and nameplates; timeline wall and title sign |
| `src/Collision.cpp`, `src/Picking.cpp` | AABB collision, mouse ray picking |
| `src/ExhibitData.cpp`, `src/Gui.cpp`, `src/GuiPanels.cpp` | Exhibit data and history texts, control panel, info card and help window |
| `src/Shader.cpp`, `src/Texture.cpp` | Shader compiling, texture loading with mipmaps |
| `include/Scene.h` | Shared data (Transform, Material, Exhibit, Light) |
| `shaders/` | `basic.*` lighting, shadows, textures, reflections · `shadow.*` depth pass · `bright`, `blur`, `composite` post-processing |
| `tools/make_panels.py` | Draws the timeline, title sign and nameplate images |
| `assets/` | Models and textures, sources in [`ASSETS.md`](ASSETS.md) |

## More
- Who did what: [`CONTRIBUTIONS.md`](CONTRIBUTIONS.md)
- Asset sources and licenses: [`ASSETS.md`](ASSETS.md)
- Generative AI usage: [`AI_USAGE.md`](AI_USAGE.md)

## License
Our code is released under the [MIT License](LICENSE). The 3D models and textures in `assets/` are not ours: they keep their own licenses, listed with their sources in [`ASSETS.md`](ASSETS.md). Libraries in `external/` and the ones downloaded by CMake keep their own licenses too.
