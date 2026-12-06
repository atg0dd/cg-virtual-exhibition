#version 410 core

// Bloom step 2: Gaussian blur along one direction (9 taps). Blurring horizontally and
// then vertically equals a 2D blur at a fraction of the cost ("separable" filter).
in vec2 vUV;
out vec4 FragColor;

uniform sampler2D image;
uniform vec2 direction;   // one texel along x OR along y

const float weight[5] = float[](0.227027, 0.1945946, 0.1216216, 0.054054, 0.016216);

void main()
{
    vec3 sum = texture(image, vUV).rgb * weight[0];
    for (int i = 1; i < 5; ++i)
    {
        sum += texture(image, vUV + direction * float(i)).rgb * weight[i];
        sum += texture(image, vUV - direction * float(i)).rgb * weight[i];
    }
    FragColor = vec4(sum, 1.0);
}
