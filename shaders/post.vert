#version 410 core

// One triangle that covers the whole screen, made from gl_VertexID alone (no vertex buffer):
//   vertex 0 -> (-1,-1), 1 -> (3,-1), 2 -> (-1,3). The part outside the screen is clipped.
out vec2 vUV;

void main()
{
    vec2 p = vec2((gl_VertexID == 1) ? 3.0 : -1.0, (gl_VertexID == 2) ? 3.0 : -1.0);
    vUV = p * 0.5 + 0.5;
    gl_Position = vec4(p, 0.0, 1.0);
}
