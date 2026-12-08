#version 410 core

// Must match Renderer::MAX_SPOTS
#define MAX_SPOTS 8

in vec3 vWorldPos;
in vec3 vNormal;
in vec2 vUV;
in vec3 vLocalPos;
in vec3 vLocalNormal;

out vec4 FragColor;

// Material
uniform vec3 objectColor;
uniform float shininess;
uniform float highlight;   // 1.0 for the exhibit selected in the GUI, else 0.0
uniform float emissive;    // 1.0 = glows by itself (lamp fixtures), lighting is skipped
uniform float rainbow;     // 1.0 = color comes from the surface position instead of objectColor
uniform float specularStrength;   // 0 = no highlight (matte print), 1 = normal
uniform float metallic;    // 0 = white highlight (plastic), 1 = colored highlight, weak diffuse (metal)
uniform float reflectivity; // 0 = no mirror image; how much of the room it reflects head-on

// Reflections: the room captured into a cube map from its middle (environment mapping)
uniform samplerCube envMap;
uniform float reflectionsOn;
uniform float envMaxLod;   // the smallest (blurriest) mipmap level

// Floor textures (only used when floorTexture / floorNormal are 1.0)
uniform sampler2D floorColorMap;
uniform sampler2D floorNormalMap;
uniform float floorTexture;    // 1.0 = color comes from the wood texture
uniform float floorNormal;     // 1.0 = per-pixel normal from the normal map
uniform float floorTile;       // meters covered by one copy of the texture
uniform float normalStrength;  // scales the bumps: 0 = flat

// Image on an exhibit or wall panel, read with the mesh's own UVs (vUV)
uniform sampler2D albedoMap;
uniform float useAlbedoMap;    // 1.0 = color comes from albedoMap
uniform float triplanar;       // 1.0 = project albedoMap from 3 sides instead of using vUV
uniform float textureScale;    // triplanar: copies of the image per model unit

// Gamma correction. Colors arrive LINEAR (converted on the CPU, and sRGB textures are
// decoded by the GPU) and lighting adds linear light. The output is LINEAR HDR (may be
// above 1.0); exposure, tone mapping and the gamma encode happen in composite.frag.
uniform float gammaOn;

uniform vec3 viewPos;
uniform vec3 ambientColor;  // light from above that reaches everything, so shadows aren't pure black
uniform vec3 ambientGround; // light bounced up from the floor (hemisphere ambient)

// Room light: a point light that shines in every direction
uniform vec3 lightPos;
uniform vec3 lightColor;

// Spotlights: one per exhibit. They share color and cone, each has its own position/direction.
uniform int spotCount;
uniform vec3 spotPos[MAX_SPOTS];
uniform vec3 spotDir[MAX_SPOTS];   // unit vector, where the lamp points
uniform vec3 spotColor;
uniform float spotCosInner;        // cos(inner angle): full brightness inside this cone
uniform float spotCosOuter;        // cos(outer angle): dark outside this cone

// Shadow maps: layer i = depth of the scene as seen from spotlight i
uniform sampler2DArrayShadow shadowMaps;
uniform mat4 spotMatrix[MAX_SPOTS];   // world -> spotlight i's clip space
uniform float shadowsOn;              // 1.0 = test shadows
uniform float softShadows;            // 1.0 = 3 x 3 PCF
uniform float normalOffset;           // meters to step off the surface before testing

// Light gets weaker with distance d:  1 / (1 + k1*d + k2*d^2)
float attenuation(float d, float k1, float k2)
{
    return 1.0 / (1.0 + k1 * d + k2 * d * d);
}

// HSV -> RGB. h = hue (0..1 around the color wheel), s = saturation, v = brightness
vec3 hsv2rgb(float h, float s, float v)
{
    vec3 rgb = clamp(abs(mod(h * 6.0 + vec3(0.0, 4.0, 2.0), 6.0) - 3.0) - 1.0, 0.0, 1.0);
    return v * mix(vec3(1.0), rgb, s);
}

// sRGB color -> linear light (approximated by the power 2.2)
vec3 decode(vec3 c) { return (gammaOn > 0.5) ? pow(c, vec3(2.2)) : c; }

// A color texture is always decoded to linear by the GPU (sRGB format).
// With gamma correction off, undo that so it looks as stored.
vec3 colorTexture(vec3 linearRGB) { return (gammaOn > 0.5) ? linearRGB : pow(linearRGB, vec3(1.0 / 2.2)); }

// Triplanar mapping: the model has no UVs, so use its own position as coordinates.
// Look at it along x (use y,z), along y (use x,z) and along z (use x,y), then blend
// the three by how much the surface faces each axis. Model space keeps the
// texture glued to the model when it moves or turns.
vec3 triplanarSample(sampler2D tex, vec3 p, vec3 n, float scale)
{
    vec3 w = pow(abs(normalize(n)), vec3(4.0));   // sharpen the blend: mostly one projection
    w /= (w.x + w.y + w.z);
    vec3 x = texture(tex, p.yz * scale).rgb;
    vec3 y = texture(tex, p.xz * scale).rgb;
    vec3 z = texture(tex, p.xy * scale).rgb;
    return x * w.x + y * w.y + z * w.z;
}

// How much of spotlight i reaches this point: 1 = fully lit, 0 = fully in shadow.
// 'worldPos' is already pushed a little off the surface (see normalOffset).
float spotVisibility(int i, vec3 worldPos)
{
    // Where is this point in the spotlight's image? clip -> NDC (-1..1) -> texture (0..1)
    vec4 clip = spotMatrix[i] * vec4(worldPos, 1.0);
    vec3 p = clip.xyz / clip.w * 0.5 + 0.5;
    if (p.z >= 1.0)
        return 1.0;   // farther than the light's far plane: no information, treat as lit

    // texture() on a shadow sampler compares p.z with the stored depth and returns
    // 1 (the lamp sees this point) or 0 (something closer blocks it), blended over 2 x 2 texels.
    if (softShadows < 0.5)
        return texture(shadowMaps, vec4(p.xy, float(i), p.z));

    // PCF (percentage-closer filtering): average 9 tests in a 3 x 3 block -> soft edge
    vec2 texel = 1.0 / vec2(textureSize(shadowMaps, 0).xy);
    float lit = 0.0;
    for (int y = -1; y <= 1; ++y)
        for (int x = -1; x <= 1; ++x)
            lit += texture(shadowMaps, vec4(p.xy + vec2(x, y) * texel, float(i), p.z));
    return lit / 9.0;
}

// Phong diffuse + specular for one light. N, V, L are unit vectors.
vec3 phong(vec3 N, vec3 V, vec3 L, vec3 color, vec3 albedo)
{
    float diff = max(dot(N, L), 0.0);
    vec3 R = reflect(-L, N);                                       // light ray mirrored around N
    float spec = (diff > 0.0) ? pow(max(dot(R, V), 0.0), shininess) : 0.0;  // no highlight on the dark side
    // Metals reflect light in their own color and scatter little of it diffusely
    vec3 diffuseColor = albedo * (1.0 - 0.75 * metallic);
    vec3 specColor = mix(vec3(0.5), albedo * 1.5, metallic);
    return (diff * diffuseColor + spec * specularStrength * specColor) * color;
}

void main()
{
    if (emissive > 0.5)
    {
        FragColor = vec4(objectColor * 4.0, 1.0);   // brighter than white: lamp lenses glow (bloom)
        return;
    }

    // Interpolation shortens normals, so re-normalize per pixel
    vec3 N = normalize(vNormal);
    // Shadow tests use a point stepped slightly off the real surface (along the
    // mesh normal, not the bumpy normal-mapped one) so it doesn't shadow itself
    vec3 shadowPos = vWorldPos + N * normalOffset;
    vec3 V = normalize(viewPos - vWorldPos);   // pixel -> camera

    // Base surface color. Rainbow: hue changes with height and across the surface,
    // in the model's own space so the colors stay stuck to it when it turns.
    vec3 albedo = objectColor;
    if (useAlbedoMap > 0.5)
    {
        if (triplanar > 0.5)
            albedo = colorTexture(triplanarSample(albedoMap, vLocalPos, vLocalNormal, textureScale)) * objectColor;
        else
            albedo = colorTexture(texture(albedoMap, vUV).rgb);
    }
    if (rainbow > 0.5)
        albedo = decode(hsv2rgb(fract(0.85 * vLocalPos.y + 0.6 * (vLocalPos.x - vLocalPos.z)), 0.7, 1.0));

    if (floorTexture > 0.5 || floorNormal > 0.5)
    {
        // Planar mapping: the floor is flat, so its world X/Z position can be the texture
        // coordinate directly (no UVs needed, and the texture never stretches).
        // v runs along -Z so that (u, v, up) is a right-handed frame - see the normal map below.
        vec2 uv = vec2(vWorldPos.x, -vWorldPos.z) / floorTile;

        if (floorTexture > 0.5)
            albedo = colorTexture(texture(floorColorMap, uv).rgb);

        if (floorNormal > 0.5)
        {
            // A normal map stores a direction per pixel in "tangent space":
            //   x = along u, y = along v, z = straight out of the surface. RGB 0..1 -> -1..1
            vec3 t = texture(floorNormalMap, uv).rgb * 2.0 - 1.0;
            t.xy *= normalStrength;

            // Tangent space -> world space with the TBN frame of the floor:
            //   T (u direction) = +X,  B (v direction) = -Z,  N = +Y
            //   world = T * t.x + B * t.y + N * t.z
            N = normalize(vec3(t.x, t.z, -t.y));
        }
    }

    // Hemisphere ambient: facing up (N.y = 1) gets the light from above, facing down the floor bounce
    vec3 ambient = mix(ambientGround, ambientColor, 0.5 + 0.5 * N.y);
    vec3 color = ambient * albedo;

    // Room light
    vec3 toLight = lightPos - vWorldPos;
    float d = length(toLight);
    color += phong(N, V, toLight / d, lightColor, albedo) * attenuation(d, 0.07, 0.017);

    // Spotlights
    for (int i = 0; i < spotCount; ++i)
    {
        toLight = spotPos[i] - vWorldPos;
        d = length(toLight);
        vec3 L = toLight / d;

        // Angle between the lamp's axis and the ray to this pixel, as a cosine.
        // smoothstep fades from 0 (outer edge) to 1 (inner cone) -> soft edge.
        float cosTheta = dot(-L, spotDir[i]);
        float cone = smoothstep(spotCosOuter, spotCosInner, cosTheta);

        if (cone > 0.0)
        {
            float visible = (shadowsOn > 0.5) ? spotVisibility(i, shadowPos) : 1.0;
            color += phong(N, V, L, spotColor, albedo) * cone * visible * attenuation(d, 0.09, 0.032);
        }
    }

    // Environment reflection: look up the room in the mirrored view direction. Fresnel:
    // every surface becomes more mirror-like at grazing angles (Schlick's approximation).
    // Low shininess reads a smaller, blurrier mipmap = a rough, soft reflection.
    if (reflectionsOn > 0.5 && reflectivity > 0.0)
    {
        vec3 R = reflect(-V, N);
        float roughness = 1.0 - clamp(log2(shininess) / 8.0, 0.0, 1.0);   // shininess 256 -> 0
        vec3 env = textureLod(envMap, R, roughness * envMaxLod).rgb;
        float fresnel = reflectivity + (1.0 - reflectivity) * pow(1.0 - max(dot(N, V), 0.0), 5.0);
        vec3 tint = mix(vec3(1.0), albedo, metallic);   // metals color their reflection
        color += env * tint * fresnel;
    }

    // Selected exhibit gets a soft warm glow so you can see what you are editing
    color += highlight * decode(vec3(0.20, 0.16, 0.05));

    FragColor = vec4(color, 1.0);   // linear HDR, see composite.frag
}
