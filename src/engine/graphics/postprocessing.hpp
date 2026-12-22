#ifndef POSTPROCESSING_HPP
#define POSTPROCESSING_HPP

#include "shader_program.hpp"
#include "mesh_buffer.hpp"
#include "core/json_utility.hpp"
// #include <GLFW/glfw3.h>

namespace Engine {
class Postprocessing {
    friend void FrameBufferSizeCallback(GLFWwindow *, int, int);

#if !NDEBUG
    enum class DebugPass : uint32_t { NONE,
                                      DEPTH,
                                      SOBEL,
                                      BLUR,
                                      GAUSS_BLUR_H,
                                      GAUSS_BLUR_V,
                                      GAUSS_BLUR,
                                      HDR,
                                      COUNT };
    const char *debugPassNames[(int)DebugPass::COUNT] = {"NONE", "DEPTH", "SOBEL", "BLUR", "GAUSS_BLUR_H", "GAUSS_BLUR_V", "GAUSS_BLUR", "HDR"};
    DebugPass DEBUG_drawPass = DebugPass::NONE;
#endif
public:
    enum Type : uint32_t { ANTIALIASING = 0,
                           BLOOM,
                           COUNT };

    const EnumNameMap typeNames{{ANTIALIASING, "ANTIALIASING"}, {BLOOM, "BLOOM"}};

private:
    GLuint _framebuffer = 0;
    GLuint _textureHdr = 0;
    GLuint _depthbuffer = 0;
    static const int AUXILIAR_BUFFER_COUNT = 2;
    GLuint _auxFrameBuffers[AUXILIAR_BUFFER_COUNT] = {0};
    GLuint _auxTextures[AUXILIAR_BUFFER_COUNT] = {0};
    GLint _currentAuxFramebufferIdx = 0;
    GLint _prevAuxFramebufferIdx = -1;
    struct {
        ShaderProgram program;
        int farLoc, nearLoc;
    } _sobel, _depth;
    struct {
        ShaderProgram program;
        int radiusLoc;
    } _blur;
    struct {
        ShaderProgram program;
        int directionLoc;
    } _gaussianBlur;
    struct {
        ShaderProgram program;
        int thresholdLoc;
    } _hdr;
    struct {
        ShaderProgram program;
    } _antialiasing, _basic;
    struct {
        ShaderProgram program;
        int exposureLoc;
    } _bloom;
    MeshBuffer _quad;

    struct Config {
        std::array<bool, Type::COUNT> flagStates;
        int8_t blurRadius = 0;
        int8_t gaussBlurPassCount = 1;
        float hdrThreshold = 5.2f;
        float exposure = 1.0f;
        float gaussianDeviation = 1.0f;

        JSON_PARSE_DECL
    } _config;
    uint16_t _flags = 0;

public:
    void Init();
    void Free();

private:
    void InitBuffers();
    void FreeBuffers();
    void ResizeBuffers(int width, int height);

    void InitShaders();
    void FreeShaders();

public:
#if DEBUG_MODE
    bool DEBUG_Draw();
#endif
    void Draw();
    void DrawAntialiasing();
    void DrawBloom();

private:
    void DepthPass(const GLuint drawFbo, const GLuint depthTextureId) const;

    void SobelPass(const GLuint drawFbo, const GLuint textureId) const;
    void AntialiasingPass(const GLuint drawFbo, const GLuint colorTextureId, const GLuint edgesTextureId) const;

    void HdrPass(const GLuint drawFbo, const GLuint hdrTextureId) const;
    void BlurPass(const GLuint drawFbo, const GLuint colorTextureId) const;
    void GaussianBlurPassLoop();
    void GaussianBlurPass(const GLuint drawFbo, const GLuint colorTextureId, const vec2 &direction) const;
    inline void GaussianBlurHorizontalPass(const GLuint drawFbo, const GLuint colorTextureId) const {
        GaussianBlurPass(drawFbo, colorTextureId, {1, 0});
    }
    inline void GaussianBlurVerticalPass(const GLuint drawFbo, const GLuint colorTextureId) const {
        GaussianBlurPass(drawFbo, colorTextureId, {0, 1});
    }
    void BloomPass(const GLuint drawFbo, const GLuint colorTextureId, const GLuint blurTextureId) const;
    inline void SelectNextAuxFramebuffer() {
        _prevAuxFramebufferIdx = _currentAuxFramebufferIdx;
        _currentAuxFramebufferIdx = (_currentAuxFramebufferIdx + 1) % AUXILIAR_BUFFER_COUNT;
    }

public:
    void StartFrameBuffer() const;
    static void UnbindFrameBuffer();
    void SetFlag(Type flag, bool value);
    bool HasFlag(Type flag) const;

    void SetCameraFarUniforms(float far) const;
    void SetCameraNearUniforms(float near) const;
    void SetHdrThresholdUniform(float hdrThreshold) const;
    void SetExposureUniform(float exposure) const;
    void SetBlurRadiusUniform(int radius) const;
    void SetGaussianBlurRadiusUniforms(int radius, float deviation) const;

private:
    JSON_PARSE_DECL
    public:
    JSON_FILE_IO_DECL

#if DEBUG_MODE
public:
    IMGUI_UTILITY_EDIT_DECL;
#endif
};
extern Postprocessing postprocessing;
} // namespace Engine

#endif