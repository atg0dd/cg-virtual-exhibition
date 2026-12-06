#pragma once

#include <glad/gl.h>

#include "Scene.h"
#include "Shader.h"

// Renders the scene into an off-screen HDR image (16-bit float colors, so light can
// be brighter than 1.0) with 4x multisampling, then draws that image to the screen
// with exposure, bloom, tone mapping and gamma applied.
//
//   begin()  ->  draw the scene as usual  ->  end()
class PostProcess
{
public:
    static constexpr int SAMPLES = 4;   // MSAA: 4 depth/coverage tests per pixel, smooth edges
    static constexpr int BLUR_PASSES = 5; // horizontal + vertical blur pairs; more = wider glow

    PostProcess();
    ~PostProcess();

    PostProcess(const PostProcess&) = delete;
    PostProcess& operator=(const PostProcess&) = delete;

    // Binds the HDR target (re-created when the window size changes) and clears it
    void begin(int width, int height);

    // Resolves the multisampled image, builds the bloom, and composites to the screen
    void end(const Scene& scene);

private:
    void create(int width, int height);
    void destroy();
    void drawFullscreen() const;

    int m_width = 0, m_height = 0;

    GLuint m_msaaFbo = 0, m_msaaColor = 0, m_msaaDepth = 0;   // multisampled render target
    GLuint m_resolveFbo = 0, m_hdrTexture = 0;                // resolved: 1 sample per pixel
    GLuint m_bloomFbo[2] = {0, 0}, m_bloomTexture[2] = {0, 0}; // half size, ping-pong blur
    GLuint m_emptyVao = 0;                                     // core profile needs a VAO bound

    Shader m_brightShader;
    Shader m_blurShader;
    Shader m_compositeShader;
};
