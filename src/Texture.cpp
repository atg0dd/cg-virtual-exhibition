#include "Texture.h"

#include <cstdio>
#include <cstring>

// stb_image is a single header; this define puts its implementation in this .cpp (once per program)
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

// Anisotropic filtering keeps a floor sharp when seen at a low angle.
// It's an extension in GL 4.1 (core only in 4.6), so check for it and use the raw enum values.
static const GLenum TEXTURE_MAX_ANISOTROPY = 0x84FE;
static const GLenum MAX_TEXTURE_MAX_ANISOTROPY = 0x84FF;

static bool hasAnisotropy()
{
    GLint count = 0;
    glGetIntegerv(GL_NUM_EXTENSIONS, &count);
    for (GLint i = 0; i < count; ++i)
    {
        const char* name = reinterpret_cast<const char*>(glGetStringi(GL_EXTENSIONS, i));
        if (name && (std::strcmp(name, "GL_EXT_texture_filter_anisotropic") == 0 ||
                     std::strcmp(name, "GL_ARB_texture_filter_anisotropic") == 0))
            return true;
    }
    return false;
}

Texture::Texture(const std::string& path, bool srgb)
{
    // Image files start at the top row, OpenGL's v = 0 is the bottom row
    stbi_set_flip_vertically_on_load(true);

    int width = 0, height = 0, channels = 0;
    unsigned char* pixels = stbi_load(path.c_str(), &width, &height, &channels, 0);
    if (!pixels)
    {
        std::fprintf(stderr, "Texture: cannot load %s (%s)\n", path.c_str(), stbi_failure_reason());
        return;
    }

    GLenum format = GL_RGB, internalFormat = GL_RGB8;
    switch (channels)
    {
        case 1: format = GL_RED;  internalFormat = GL_R8;    break;
        case 2: format = GL_RG;   internalFormat = GL_RG8;   break;
        case 3: format = GL_RGB;  internalFormat = srgb ? GL_SRGB8 : GL_RGB8;  break;
        default: format = GL_RGBA; internalFormat = srgb ? GL_SRGB8_ALPHA8 : GL_RGBA8; break;
    }

    glGenTextures(1, &m_id);
    glBindTexture(GL_TEXTURE_2D, m_id);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);   // rows of RGB images aren't always 4-byte aligned
    glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, format, GL_UNSIGNED_BYTE, pixels);
    glGenerateMipmap(GL_TEXTURE_2D);         // smaller copies for far away surfaces

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    static const bool anisotropy = hasAnisotropy();
    if (anisotropy)
    {
        GLfloat maxAniso = 1.0f;
        glGetFloatv(MAX_TEXTURE_MAX_ANISOTROPY, &maxAniso);
        glTexParameterf(GL_TEXTURE_2D, TEXTURE_MAX_ANISOTROPY, maxAniso < 8.0f ? maxAniso : 8.0f);
    }

    stbi_image_free(pixels);
    std::printf("Texture: loaded %s (%dx%d, %d channels)\n", path.c_str(), width, height, channels);
}

Texture::Texture(unsigned char r, unsigned char g, unsigned char b)
{
    const unsigned char pixel[3] = {r, g, b};
    glGenTextures(1, &m_id);
    glBindTexture(GL_TEXTURE_2D, m_id);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB8, 1, 1, 0, GL_RGB, GL_UNSIGNED_BYTE, pixel);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
}

Texture::~Texture()
{
    if (m_id)
        glDeleteTextures(1, &m_id);
}

void Texture::bind(int unit) const
{
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, m_id);
}
