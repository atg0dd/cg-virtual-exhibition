#version 410 core

// Bloom step 1: keep only what is brighter than the threshold (after exposure).
// A soft knee fades it in instead of a hard cut, so the glow has no sharp edge.
in vec2 vUV;
out vec4 FragColor;

uniform sampler2D hdrImage;
uniform float exposure;
uniform float threshold;

void main()
{
    vec3 c = texture(hdrImage, vUV).rgb * exposure;
    float brightness = max(c.r, max(c.g, c.b));

    const float knee = 0.5;
    float soft = clamp(brightness - threshold + knee, 0.0, 2.0 * knee);
    soft = soft * soft / (4.0 * knee + 1e-4);
    float contribution = max(soft, brightness - threshold) / max(brightness, 1e-4);

    FragColor = vec4(c * contribution, 1.0);
}
