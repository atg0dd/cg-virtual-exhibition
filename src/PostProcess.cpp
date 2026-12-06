#include "PostProcess.h"

#include <cstdio>

PostProcess::PostProcess()
    : m_compositeShader(SHADER_DIR "post.vert", SHADER_DIR "composite.frag")
{
    glGenVertexArrays(1, &m_emptyVao);
}

PostProcess::~PostProcess()
{
    destroy();
    glDeleteVertexArrays(1, &m_emptyVao);
}

void PostProcess::create(int width, int height)
{
    m_width = width;
    m_height = height;

    // Multisampled target: renderbuffers (they can't be sampled, only resolved)
    glGenFramebuffers(1, &m_msaaFbo);
    glBindFramebuffer(GL_FRAMEBUFFER, m_msaaFbo);

    glGenRenderbuffers(1, &m_msaaColor);
    glBindRenderbuffer(GL_RENDERBUFFER, m_msaaColor);
    glRenderbufferStorageMultisample(GL_RENDERBUFFER, SAMPLES, GL_RGBA16F, width, height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, m_msaaColor);

    glGenRenderbuffers(1, &m_msaaDepth);
    glBindRenderbuffer(GL_RENDERBUFFER, m_msaaDepth);
    glRenderbufferStorageMultisample(GL_RENDERBUFFER, SAMPLES, GL_DEPTH_COMPONENT24, width, height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, m_msaaDepth);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::fprintf(stderr, "PostProcess: MSAA framebuffer is incomplete\n");

    // Resolved target: a normal texture the post shaders can read
    glGenFramebuffers(1, &m_resolveFbo);
    glBindFramebuffer(GL_FRAMEBUFFER, m_resolveFbo);

    glGenTextures(1, &m_hdrTexture);
    glBindTexture(GL_TEXTURE_2D, m_hdrTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, width, height, 0, GL_RGBA, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_hdrTexture, 0);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::fprintf(stderr, "PostProcess: resolve framebuffer is incomplete\n");

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void PostProcess::destroy()
{
    glDeleteFramebuffers(1, &m_msaaFbo);
    glDeleteRenderbuffers(1, &m_msaaColor);
    glDeleteRenderbuffers(1, &m_msaaDepth);
    glDeleteFramebuffers(1, &m_resolveFbo);
    glDeleteTextures(1, &m_hdrTexture);
    m_msaaFbo = m_msaaColor = m_msaaDepth = m_resolveFbo = m_hdrTexture = 0;
}

void PostProcess::begin(int width, int height)
{
    if (width != m_width || height != m_height)
    {
        destroy();
        create(width, height);
    }

    glBindFramebuffer(GL_FRAMEBUFFER, m_msaaFbo);
    glViewport(0, 0, width, height);
    glClearColor(0.01f, 0.01f, 0.012f, 1.0f);   // linear; the room is closed, so rarely seen
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void PostProcess::drawFullscreen() const
{
    glBindVertexArray(m_emptyVao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
}

void PostProcess::end(const Scene& scene)
{
    // 1. Resolve: average the 4 samples of every pixel into the HDR texture
    glBindFramebuffer(GL_READ_FRAMEBUFFER, m_msaaFbo);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, m_resolveFbo);
    glBlitFramebuffer(0, 0, m_width, m_height, 0, 0, m_width, m_height, GL_COLOR_BUFFER_BIT, GL_NEAREST);

    // 2. Composite to the screen: exposure, tone mapping, gamma
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(0, 0, m_width, m_height);
    glDisable(GL_DEPTH_TEST);

    m_compositeShader.use();
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_hdrTexture);
    m_compositeShader.setInt("hdrImage", 0);
    m_compositeShader.setFloat("exposure", scene.exposure);
    m_compositeShader.setFloat("toneMapOn", scene.toneMapping ? 1.0f : 0.0f);
    m_compositeShader.setFloat("gammaOn", scene.gammaCorrection ? 1.0f : 0.0f);
    drawFullscreen();

    glEnable(GL_DEPTH_TEST);
}
