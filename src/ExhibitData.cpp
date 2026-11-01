// ============================================================================
//  ExhibitData.cpp  -  TEAMMATE B: "Fill the museum"
// ============================================================================
//
//  Goal: describe every exhibit: which model, where it stands, its material,
//  and the history text shown on the info card (GuiPanels.cpp).
//
//  How to work:
//      git checkout main && git pull && git checkout -b feature/exhibit-content
//      Do the TODOs in order. Rebuild + run after each one.
//      Commit after each TODO, push, open a Pull Request.
//
//  Tasks (this file):
//      TODO(B-1)  4 more exhibits
//  Tasks (GuiPanels.cpp):
//      TODO(B-2)  exhibit info card
//      TODO(B-3)  help window
//
//  Notes:
//    - Model files come from teammate A (assets/models/). Until a file
//      exists, that exhibit is drawn as a cube - that's fine, keep going.
//    - Use ONLY plain English letters in strings (no e-acute, no Korean,
//      no curly quotes) - the default ImGui font can't show them.
//    - Keys 1..5 in the program select exhibits in the order of this list.
// ============================================================================

#include "ExhibitData.h"

std::vector<Exhibit> createExhibits()
{
    std::vector<Exhibit> list;

    // ---------------------------------------------------------------------
    // EXAMPLE (done for you): the Utah Teapot, center of the back wall.
    // ---------------------------------------------------------------------
    Exhibit teapot;
    teapot.modelFile = "teapot.obj";

    // position = TOP of the pedestal: x, y (pedestal height), z.
    // The room is 16 m wide (x: -8..8) and 12 m deep (z: -6..6),
    // back wall at z = -6. The camera starts at z = 4.5 looking at -z.
    teapot.transform.position = glm::vec3(0.0f, 1.0f, -4.5f);
    teapot.transform.rotation = glm::vec3(0.0f, 30.0f, 0.0f);   // degrees, turned a bit toward the visitor
    teapot.transform.scale    = glm::vec3(0.9f);                // largest side = 0.9 m

    teapot.material.color     = glm::vec3(0.90f, 0.90f, 0.92f); // glossy white porcelain
    teapot.material.shininess = 96.0f;

    teapot.info.title   = "Utah Teapot";
    teapot.info.year    = 1975;
    teapot.info.creator = "Martin Newell, University of Utah";
    teapot.info.description =
        "Martin Newell needed a real object to test his rendering research, so he "
        "sketched his own Melitta teapot on graph paper and typed the curves in by hand "
        "as Bezier patches. The data was shared freely and the teapot became the "
        "\"hello world\" of 3D graphics: it appears in OpenGL (glutSolidTeapot), "
        "Pixar's Toy Story, and countless papers.";

    list.push_back(teapot);

    // ---------------------------------------------------------------------
    // TODO(B-1): add 4 more exhibits by copying the block above.
    //
    //   model file      suggested position (x, y, z)    find out
    //   bunny.obj       (-5.0, 1.0, -4.0)               Stanford Bunny  - year? who scanned it? how?
    //   dragon.obj      ( 5.0, 1.0, -4.0)               Stanford Dragon - year? why so many triangles?
    //   suzanne.obj     (-5.0, 1.0,  2.0)               Blender Suzanne - year? why a monkey?
    //   spot.obj        ( 5.0, 1.0,  2.0)               Spot the cow    - year? who made it? why a cow?
    //
    //   For each one choose:
    //     - rotation.y so it faces the room center
    //     - scale (0.6 .. 1.2 looks good)
    //     - a material: color (r, g, b each 0..1) and shininess
    //       (8 = clay/matte, 32 = plastic, 128 = polished metal/porcelain)
    //     - title, year, creator, and a 2-4 sentence description in your own words
    //
    //   Tip: give each variable its own name (bunny, dragon, ...), and don't
    //        forget list.push_back(...) at the end of each block.
    //
    // Check: run the program, press 1..5. The Control Panel's "Selected" box
    //        shows your titles, and the selected exhibit glows slightly.
    // ---------------------------------------------------------------------


    return list;
}
