#version 410 core

// Final pass: HDR scene image -> what the monitor shows.
in vec2 vUV;
out vec4 FragColor;

uniform sampler2D hdrImage;   // linear light, may be brighter than 1.0
uniform sampler2D bloomImage; // blurred bright parts (already exposed)
uniform float bloomStrength;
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

    // Linear -> sRGB for the monitor (approximated by the power 1/2.2)
    if (gammaOn > 0.5)
        color = pow(clamp(color, 0.0, 1.0), vec3(1.0 / 2.2));

    FragColor = vec4(color, 1.0);
}
