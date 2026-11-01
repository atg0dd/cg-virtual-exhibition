#version 410 core

in vec3 vWorldPos;
in vec3 vNormal;

out vec4 FragColor;

uniform vec3 objectColor;
uniform vec3 lightPos;
uniform vec3 lightColor;
uniform vec3 viewPos;
uniform float shininess;
uniform float highlight;   // 1.0 for the exhibit selected in the GUI, else 0.0

void main()
{
    // Interpolation shortens normals, so re-normalize per pixel
    vec3 N = normalize(vNormal);
    vec3 L = normalize(lightPos - vWorldPos);   // pixel -> light
    vec3 V = normalize(viewPos - vWorldPos);    // pixel -> camera
    vec3 R = reflect(-L, N);                    // light ray mirrored around N

    // Phong: ambient + diffuse + specular
    vec3 ambient  = 0.15 * lightColor;
    vec3 diffuse  = max(dot(N, L), 0.0) * lightColor;
    vec3 specular = 0.5 * pow(max(dot(R, V), 0.0), shininess) * lightColor;

    vec3 color = (ambient + diffuse) * objectColor + specular;
    // Selected exhibit gets a soft warm glow so you can see what you are editing
    color += highlight * vec3(0.20, 0.16, 0.05);

    FragColor = vec4(color, 1.0);
}
