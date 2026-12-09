// ============================================================================
//  Timeline.cpp  -  pictures on the walls
//
//  The computer graphics history timeline on the left wall and the title sign
//  on the back wall. The images are drawn by tools/make_panels.py.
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
// ============================================================================

#include "Timeline.h"

namespace timeline {

std::vector<WallPanel> buildPanels()
{
    std::vector<WallPanel> panels;

    // Timeline: 6 x 1.5 m (4 : 1, same as the image) on the left wall, facing +x.

    // timeline.png is drawn by tools/make_panels.py
    WallPanel history;
    history.transform.position = glm::vec3(-7.88f, 2.2f, -1.0f);
    history.transform.rotation = glm::vec3(0.0f, 90.0f, 0.0f);
    history.transform.scale    = glm::vec3(6.0f, 1.5f, 1.0f);
    history.imageFile          = "timeline.png";
    panels.push_back(history);

    // Title sign: 4 x 0.6 m on the back wall, straight ahead from the entrance.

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
