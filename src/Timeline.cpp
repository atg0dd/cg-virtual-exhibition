// ============================================================================
//  Timeline.cpp  -  TEAMMATE D (Enkhjin): "The history wall"
// ============================================================================
//
//  Goal: a museum has more than objects on pedestals. Hang pictures on the
//  walls: a big timeline of computer graphics history, and a title sign.
//  Then give Spot the Cow its real texture.
//
//  This is the "texture" part of the project guide (appearance modeling):
//  an image file is loaded to the GPU and the shader reads a color from it
//  for every pixel, using the UV coordinates of the surface.
//
//  How a WallPanel works (see Scene.h):
//      A flat 1 x 1 square that faces +Z (toward the front of the room).
//          transform.scale     x = width, y = height in meters  (z is ignored)
//          transform.rotation  y = turn it to face away from its wall
//          transform.position  its CENTER
//          imageFile           a picture in assets/textures/ (PNG or JPG)
//      The picture is stretched to fill the square, so make the image the
//      SAME SHAPE as the panel: a 6 m x 1.5 m panel needs a 4 : 1 image,
//      e.g. 2400 x 600 pixels.
//      If the image file is missing, the panel is drawn as a plain white
//      board - so you can place it first and make the picture afterwards.
//
//  Room coordinates (meters, see Room.h):
//      x : left (-8) .. right (+8)    y : floor (0) .. ceiling (4)
//      z : back (-6) .. front (+6)    the camera starts at the front looking to the back
//      The walls are 0.2 m thick, so their INNER surfaces are at
//          back z = -5.9    front z = +5.9    left x = -7.9    right x = +7.9
//      Put a panel 2 cm in front of the surface (e.g. x = -7.88), or it
//      flickers ("z-fighting": two surfaces at the same depth).
//
//  Which way to turn a panel (rotation.y) so it faces into the room:
//      on the back wall:  0      on the left wall:  90
//      on the front wall: 180    on the right wall: -90
//      Wrong way round = you can't see it (the back side is not drawn).
//
//  How to work:
//      git checkout main && git pull && git checkout -b feature/timeline
//      Do the TODOs in order. Rebuild + run after EACH one and look at it.
//      Commit after each TODO, push, open a Pull Request.
//
//  Tasks:
//      TODO(D-1)  the timeline image          (no code: Canva / PowerPoint / Figma)
//      TODO(D-2)  hang it on the left wall     (this file)
//      TODO(D-3)  title sign above the teapot  (this file)
//      TODO(D-4)  Spot the Cow texture         (ExhibitData.cpp, 1 line + the image)
//      TODO(D-5)  credits                      (ASSETS.md)
//
//  You only edit THIS file, ExhibitData.cpp, assets/textures/ and ASSETS.md.
//  Filenames: lowercase English letters, digits, _ only (Windows vs Mac).
// ============================================================================

#include "Timeline.h"

namespace timeline {

std::vector<WallPanel> buildPanels()
{
    std::vector<WallPanel> panels;

    // ---------------------------------------------------------------------
    // TODO(D-1): make the timeline picture (no code).
    //
    //     Size: 2400 x 600 pixels (4 : 1), export as PNG.
    //     Save as:  assets/textures/timeline.png
    //     Content: a horizontal line from left (old) to right (new) with our
    //     exhibits on it, plus a few other milestones, e.g.
    //         1963 Sketchpad (Ivan Sutherland)    1975 Utah Teapot
    //         1975 Phong shading                  1986 Pixar founded
    //         1992 OpenGL 1.0                     1994 Stanford Bunny
    //         1995 Toy Story                      1996 Stanford Dragon
    //         2002 Blender Suzanne                2012 Spot the Cow
    //     Big readable text (it is seen from 3 m away), dark text on a light
    //     background matches the walls. Check the facts you write.
    //     If you use any picture from the internet, write its source (D-5).
    // ---------------------------------------------------------------------

    // ---------------------------------------------------------------------
    // TODO(D-2): hang the timeline on the LEFT wall.
    //
    //     width x height: 6 x 1.5 m       (4 : 1, same as the image)
    //     center:  x = -7.88 (2 cm off the left wall),  y = 2.2 (eye level + a bit),
    //              z = -1.0 (between the bunny and Suzanne)
    //     rotation.y = 90   (faces +x, into the room)
    //
    // Pattern:
    //     WallPanel history;
    //     history.transform.position = glm::vec3(...);
    //     history.transform.rotation = glm::vec3(0.0f, ..., 0.0f);
    //     history.transform.scale    = glm::vec3(width, height, 1.0f);
    //     history.imageFile          = "timeline.png";
    //     panels.push_back(history);
    //
    // Check: run, turn left (arrow key). The timeline is on the wall,
    //        not mirrored, not stretched, readable when you walk up to it.
    //        Mirrored text = wrong rotation (try -90 and see what happens).
    // ---------------------------------------------------------------------

    // timeline.png is drawn by tools/make_panels.py
    WallPanel history;
    history.transform.position = glm::vec3(-7.88f, 2.2f, -1.0f);
    history.transform.rotation = glm::vec3(0.0f, 90.0f, 0.0f);
    history.transform.scale    = glm::vec3(6.0f, 1.5f, 1.0f);
    history.imageFile          = "timeline.png";
    panels.push_back(history);

    // ---------------------------------------------------------------------
    // TODO(D-3): a title sign on the BACK wall, above the teapot.
    //
    //     Make another image: "Museum of Computer Graphics History",
    //     2000 x 300 pixels, saved as assets/textures/title.png
    //     Panel: 4 x 0.6 m, center x = 0, y = 3.2, z = -5.88, rotation.y = 0
    //
    // Check: you see it straight ahead from the entrance (the start position).
    //
    // Bonus: a small label (0.6 x 0.3 m) on the wall behind each exhibit with
    //        its name and year. The bunny is at x = -5, z = -4 (back-left), so
    //        its label could go on the back wall at x = -5, y = 2.3, z = -5.88.
    //        Positions of all exhibits: ExhibitData.cpp.
    // ---------------------------------------------------------------------

    // title.png is drawn by tools/make_panels.py
    WallPanel title;
    title.transform.position = glm::vec3(0.0f, 3.2f, -5.88f);
    title.transform.rotation = glm::vec3(0.0f, 0.0f, 0.0f);
    title.transform.scale    = glm::vec3(4.0f, 0.6f, 1.0f);
    title.imageFile          = "title.png";
    panels.push_back(title);

    return panels;
}

} // namespace timeline

// ============================================================================
//  TODO(D-4): Spot the Cow's texture (ExhibitData.cpp + one image)
//
//  spot.obj already contains UV coordinates (lines starting with "vt"):
//  for every corner of every triangle, which point of the image to use.
//  The engine passes them to the shader - it just needs the image.
//
//  1. Download "spot.zip" from Keenan Crane's 3D Model Repository:
//         https://www.cs.cmu.edu/~kmcrane/Projects/ModelRepository/
//     (the same page our spot.obj came from). Inside is spot_texture.png.
//  2. Copy it to  assets/textures/spot_texture.png
//  3. In ExhibitData.cpp, in the Spot block, add one line:
//         spot.textureFile = "spot_texture.png";
//
//  Check: Spot has its black-and-white cow pattern, eyes and nose in the right
//         places. If the pattern looks scrambled, tell Bayasgalan (the image
//         may need flipping).
//
//  Bonus: the info card / help window you made before: add a line about the
//         new things - "Left-click an exhibit to select it", the timeline wall.
// ============================================================================

// ============================================================================
//  TODO(D-5): credits in ASSETS.md (no code)
//
//  Add rows to the "Textures & libraries" table for:
//      spot_texture.png  - Keenan Crane, same URL as spot.obj, CC0 1.0
//      timeline.png, title.png - "made by Enkhjin" + the tool you used
//                                 (+ the source of every picture inside them)
//  The professor checks this: an asset without a source can cost points.
// ============================================================================
