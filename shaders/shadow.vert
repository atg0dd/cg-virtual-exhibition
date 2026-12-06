#version 410 core

// Depth-only pass for shadow mapping: draws the scene as seen from one
// spotlight. Only the depth buffer is written (no color), so the fragment
// shader has nothing to do.

layout(location = 0) in vec3 aPos;

uniform mat4 model;
uniform mat4 lightMatrix;   // the spotlight's projection * view

void main()
{
    gl_Position = lightMatrix * model * vec4(aPos, 1.0);
}
