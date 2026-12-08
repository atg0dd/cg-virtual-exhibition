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
    teapot.labelFile = "label_teapot.png";                 // nameplate on the pedestal

    // position = TOP of the pedestal: x, y (pedestal height), z.
    // The room is 16 m wide (x: -8..8) and 12 m deep (z: -6..6),
    // back wall at z = -6. The camera starts at z = 4.5 looking at -z.
    teapot.transform.position = glm::vec3(0.0f, 1.0f, -4.5f);
    teapot.transform.rotation = glm::vec3(0.0f, 30.0f, 0.0f);   // degrees, turned a bit toward the visitor
    teapot.transform.scale    = glm::vec3(0.9f);                // largest side = 0.9 m

    teapot.material.color     = glm::vec3(0.90f, 0.90f, 0.92f); // glossy white porcelain
    teapot.material.shininess = 96.0f;
    teapot.material.reflectivity = 0.08f;                   // glazed porcelain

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
// EXHIBIT 2: Stanford Bunny
// ---------------------------------------------------------------------
    Exhibit bunny;
    bunny.modelFile = "bunny.obj";
    bunny.labelFile = "label_bunny.png";                 // nameplate on the pedestal

    bunny.transform.position = glm::vec3(-5.0f, 1.0f, -4.0f);
    bunny.transform.rotation = glm::vec3(0.0f, 50.0f, 0.0f);
    bunny.transform.scale = glm::vec3(1.0f);

    bunny.material.color = glm::vec3(0.92f, 0.91f, 0.88f);   // white plaster
    bunny.material.shininess = 48.0f;
    bunny.textureFile = "marble_color.jpg";                  // white marble statue
    bunny.material.triplanar = true;
    bunny.material.textureScale = 1.0f;
    bunny.material.color = glm::vec3(0.82f);                 // texture color, a bit darker so the veins survive the spotlight

    bunny.info.title = "Stanford Bunny";
    bunny.info.year = 1994;
    bunny.info.creator = "Greg Turk and Marc Levoy";
    bunny.info.description =
        "The Stanford Bunny was created from 3D scans of a real ceramic rabbit. "
        "Greg Turk and Marc Levoy combined multiple range scans to build a detailed "
        "polygon model. It became a famous test model for computer graphics research.";

    list.push_back(bunny);


    // ---------------------------------------------------------------------
    // EXHIBIT 3: Stanford Dragon
    // ---------------------------------------------------------------------
    Exhibit dragon;
    dragon.modelFile = "dragon.obj";
    dragon.labelFile = "label_dragon.png";                 // nameplate on the pedestal

    dragon.transform.position = glm::vec3(5.0f, 1.0f, -4.0f);
    dragon.transform.rotation = glm::vec3(0.0f, -50.0f, 0.0f);
    dragon.transform.scale = glm::vec3(0.8f);

    dragon.material.color = glm::vec3(0.85f, 0.62f, 0.28f);  // polished gold
    dragon.material.shininess = 48.0f;
    dragon.material.metallic = 1.0f;
    dragon.material.reflectivity = 0.65f;                   // polished metal mirrors the room
    dragon.textureFile = "gold_color.jpg";                   // cast gold with small flecks
    dragon.material.triplanar = true;
    dragon.material.textureScale = 1.2f;
    dragon.material.color = glm::vec3(1.0f, 0.85f, 0.65f);   // warms the pale gold texture

    dragon.info.title = "Stanford Dragon";
    dragon.info.year = 1996;
    dragon.info.creator = "Stanford University Computer Graphics Laboratory";
    dragon.info.description =
        "The Stanford Dragon was created by scanning a real dragon figurine. "
        "Around 70 scans were combined to capture its complex shape. "
        "Its high number of triangles makes it useful for testing mesh simplification "
        "and other graphics algorithms.";

    list.push_back(dragon);


    // ---------------------------------------------------------------------
    // EXHIBIT 4: Blender Suzanne
    // ---------------------------------------------------------------------
    Exhibit suzanne;
    suzanne.modelFile = "suzanne.obj";
    suzanne.labelFile = "label_suzanne.png";                 // nameplate on the pedestal

    suzanne.transform.position = glm::vec3(-5.0f, 1.0f, 2.0f);
    suzanne.transform.rotation = glm::vec3(0.0f, 110.0f, 0.0f);
    suzanne.transform.scale = glm::vec3(1.0f);

    suzanne.material.color = glm::vec3(0.60f, 0.60f, 0.62f); // matte grey clay
    suzanne.material.shininess = 16.0f;
    suzanne.textureFile = "marble_grey_color.jpg";           // grey marble bust
    suzanne.material.triplanar = true;
    suzanne.material.textureScale = 1.5f;
    suzanne.material.shininess = 48.0f;
    suzanne.material.color = glm::vec3(1.0f);

    suzanne.info.title = "Blender Suzanne";
    suzanne.info.year = 2002;
    suzanne.info.creator = "Willem-Paul van Overbruggen";
    suzanne.info.description =
        "Suzanne is a stylized monkey head included in Blender as a special 3D model. "
        "It was created as a playful addition to the software and became its mascot. "
        "Artists often use Suzanne to test materials, lighting and 3D effects.";

    list.push_back(suzanne);


    // ---------------------------------------------------------------------
    // EXHIBIT 5: Spot the Cow
    // ---------------------------------------------------------------------
    Exhibit spot;
    spot.modelFile = "spot.obj";
    spot.labelFile = "label_spot.png";                 // nameplate on the pedestal

    spot.transform.position = glm::vec3(5.0f, 1.0f, 2.0f);
    spot.transform.rotation = glm::vec3(0.0f, 70.0f, 0.0f);   // the cow faces +x in its file
    spot.transform.scale = glm::vec3(1.0f);

    spot.material.color = glm::vec3(1.0f);                   // the texture gives the color
    spot.material.shininess = 32.0f;
    spot.textureFile = "spot_texture.png";                   // uses the UVs stored in spot.obj

    spot.info.title = "Spot the Cow";
    spot.info.year = 2012;
    spot.info.creator = "Keenan Crane";
    spot.info.description =
        "Spot is a simple cartoon cow model created for computer graphics research. "
        "Its clear shape makes it useful for studying mesh processing and subdivision. "
        "It is a friendly example of how 3D models can be used to test geometry algorithms.";

    list.push_back(spot);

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
