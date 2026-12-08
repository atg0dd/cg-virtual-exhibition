# External Assets

| Asset | Source URL | License | Used for |
|---|---|---|---|
| Utah Teapot → `assets/models/teapot.obj` (6,320 tris) | https://github.com/alecjacobson/common-3d-test-models (`teapot.obj`, byte-identical copy), original data by Martin Newell, University of Utah (1975) | Public domain (freely distributed since 1975) | Exhibit 1 |
| Stanford Bunny → `assets/models/bunny.obj` (69,451 tris) | https://github.com/alecjacobson/common-3d-test-models (`stanford-bunny.obj`), originally from the Stanford 3D Scanning Repository: https://graphics.stanford.edu/data/3Dscanrep/ | Stanford 3D Scanning Repository terms: free for research and education, credit Stanford | Exhibit 2 |
| Stanford Dragon → `assets/models/dragon.obj` (202,520 tris) | Stanford 3D Scanning Repository: https://graphics.stanford.edu/data/3Dscanrep/ (`dragon_recon.tar.gz`, file `dragon_vrip_res2.ply`, 1996), converted from ASCII PLY to OBJ with a short script (vertices and faces only; normals are computed by our loader) | Stanford 3D Scanning Repository terms: free for research and education, credit the Stanford Computer Graphics Laboratory | Exhibit 3 |
| Blender Suzanne → `assets/models/suzanne.obj` (968 tris) | https://github.com/alecjacobson/common-3d-test-models (`suzanne.obj`), originally the Blender monkey primitive | Free to use (Blender built-in primitive) | Exhibit 4 |
| Spot the Cow → `assets/models/spot.obj` (5,856 tris) | Keenan Crane's 3D Model Repository: https://www.cs.cmu.edu/~kmcrane/Projects/ModelRepository/ (`spot_triangulated.obj`) | CC0 1.0 (public domain) | Exhibit 5 |

## Textures & libraries

| Asset | Source URL | License | Used for |
|---|---|---|---|
| WoodFloor051 (1K, Color + NormalGL) → `assets/textures/wood_floor_*.jpg` | https://ambientcg.com/view?id=WoodFloor051 | CC0 1.0 | Floor color + normal map |
| Marble005 (1K, Color) → `assets/textures/marble_color.jpg` | https://ambientcg.com/view?id=Marble005 | CC0 1.0 | Stanford Bunny (triplanar) |
| Metal048C (1K, Color) → `assets/textures/gold_color.jpg` | https://ambientcg.com/view?id=Metal048C | CC0 1.0 | Stanford Dragon (triplanar) |
| Marble012 (1K, Color) → `assets/textures/marble_grey_color.jpg` | https://ambientcg.com/view?id=Marble012 | CC0 1.0 | Blender Suzanne (triplanar) |
| Spot texture → `assets/textures/spot_texture.png` (1024 x 1024) | Keenan Crane's 3D Model Repository: https://www.cs.cmu.edu/~kmcrane/Projects/ModelRepository/ (`spot.zip`, file `spot_texture.png`) | CC0 1.0 (public domain) | Spot the Cow (UV mapped) |
| Timeline, title sign and nameplates → `assets/textures/timeline.png`, `title.png`, `label_*.png` | Made for this project, drawn by `tools/make_panels.py` (Pillow); text set in Avenir Next (macOS system font); no outside pictures | Our own work | Left wall timeline, back wall title, pedestal nameplates |
| stb_image.h v2.30 → `external/stb/` | https://github.com/nothings/stb | Public domain / MIT | Loading JPG/PNG textures |
