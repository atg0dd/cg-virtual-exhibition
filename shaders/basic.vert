#version 410 core

// Per-vertex inputs. Locations match glVertexAttribPointer in Mesh.cpp
/* aPos - variable holds the position of the current vertex (x, y, z). 
   Since the vertex shader runs once per vertex, aPos has a different value on each run.
*/
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aUV;      // texture coordinates (for textures later)

uniform mat4 model; // where the object is in the world
uniform mat4 view; // where the camera is   
uniform mat4 projection; // the camera's lens (perspective)

// Outputs, interpolated across the triangle by the rasterizer
out vec3 vWorldPos;
out vec3 vNormal;
out vec2 vUV;
out vec3 vLocalPos;   // position in the model's own space (for procedural coloring)
out vec3 vLocalNormal; // normal in the model's own space (for triplanar texturing)

void main()
{
    vec4 worldPos = model * vec4(aPos, 1.0);
    vWorldPos = worldPos.xyz;

    // Normal matrix: keeps normals perpendicular under non-uniform scaling
    vNormal = mat3(transpose(inverse(model))) * aNormal;
    vUV = aUV;
    vLocalPos = aPos;
    vLocalNormal = aNormal;

    gl_Position = projection * view * worldPos;
}

/*
   GPU transforms each vertex separately,
   then connects the transformed vertices into triangles afterwards. 
*/ 
