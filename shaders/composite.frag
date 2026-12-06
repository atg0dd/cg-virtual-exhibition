#version 410 core

// Final pass: HDR scene image -> what the monitor shows.
in vec2 vUV;
out vec4 FragColor;

uniform sampler2D hdrImage;   // linear light, may be brighter than 1.0
uniform sampler2D bloomImage; // blurred bright parts (already exposed)
uniform float bloomStrength;
uniform float vignette;       // 0 = off; how much the corners darken
uniform float exposure;
uniform float toneMapOn;
uniform float gammaOn;

// ACES filmic curve (Krzysztof Narkowicz's fit): about linear in the darks, rolls off
// smoothly toward 1.0 in the highlights, so bright spots don't clip to flat white.
vec3 acesFilm(vec3 x)
{
    return clamp((x * (2.51 * x + 0.03)) / (x * (2.43 * x + 0.59) + 0.14), 0.0, 1.0);
}

void main()
{
    vec3 color = texture(hdrImage, vUV).rgb * exposure;
    color += texture(bloomImage, vUV).rgb * bloomStrength;

    if (toneMapOn > 0.5)
        color = acesFilm(color);

    // Vignette: like a camera lens, a little darker toward the corners, which draws the eye
    // to the middle. 0 at the center, 1 at the corners (aspect-independent enough here).
    float d = length(vUV - 0.5) * 1.414;
    color *= 1.0 - vignette * smoothstep(0.35, 1.0, d);

    // Linear -> sRGB for the monitor (approximated by the power 1/2.2)
    if (gammaOn > 0.5)
        color = pow(clamp(color, 0.0, 1.0), vec3(1.0 / 2.2));

    FragColor = vec4(color, 1.0);
}
