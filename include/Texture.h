#pragma once

#include <string>

#include <glad/gl.h>

// A 2D image on the GPU (JPG/PNG loaded with stb_image).
// Repeats when UVs go past 1, with mipmaps for smooth minification.
class Texture
{
public:
    // srgb = true for COLOR images (photos, paintings): their pixels are stored
    // gamma-encoded, and the GPU converts them to linear values when sampling.
    // Keep false for DATA images like normal maps, whose numbers must stay as they are.
    explicit Texture(const std::string& path, bool srgb = false);
    Texture(unsigned char r, unsigned char g, unsigned char b);   // 1 x 1 pixel of one color
    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    bool valid() const { return m_id != 0; }
    void bind(int unit) const;   // unit = which texture slot (0, 1, ...) the shader's sampler reads

private:
    GLuint m_id = 0;
};
