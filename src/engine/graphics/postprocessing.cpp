#include "postprocessing.hpp"
#include "core/json_utility.hpp"
#include "math/types.hpp"
#include "utility.hpp"
#include "shader.hpp"
#include "mesh_2d.hpp"
#include "core/window.hpp"
#include "core/debug.hpp"
#include "defines.hpp"
#include "math/geometry.hpp"
#include "core/file_system.hpp"

#include <cstring>
#include <glm/gtc/epsilon.hpp>
#include <imgui.h>
#include <json/value.h>

#if HOT_RELOAD
#include "core/input/keyboard_device.hpp"
#endif
#if DEBUG_MODE
#include "core/input/keyboard_device.hpp"
#endif

#define JSON_PATH "json/singleton/postprocessing.json"

namespace Engine {

Postprocessing postprocessing;

#pragma region UTILITY
namespace {
void BlitFramebuffers(const GLuint src, const GLuint dest, int width, int height, GLbitfield mask, GLenum filter = GL_NEAREST) {
    glBindFramebuffer(GL_READ_FRAMEBUFFER, src);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, dest);
    glBlitFramebuffer(0, 0, width, height, 0, 0, width, height, mask, filter);
}
void CreateFramebuffer(GLuint &framebuffer, GLuint &texture, GLuint internalFormat, GLuint format, uint32_t width, uint32_t height) {
    assert(0 == framebuffer);
    assert(0 == texture);

    glCreateFramebuffers(1, &framebuffer);
    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);

    glCreateTextures(GL_TEXTURE_2D, 1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    // color channels (RGB)
    glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, GL_RGB, format, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);

    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture, 0);

    // tell OpenGL which color attachments we'll use for rendering
    // GLuint attachments[1] = {GL_COLOR_ATTACHMENT0};
    // glDrawBuffers(1, attachments);

    GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    if (GL_FRAMEBUFFER_COMPLETE != status)
        debug.error("[CreateFramebuffer] Framebuffer not complete. Status: %i", status);

    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
}
void CreateDepthbuffer(GLuint &depthbuffer, uint32_t width, uint32_t height) {
    assert(0 == depthbuffer);

    glGenTextures(1, &depthbuffer);
    glBindTexture(GL_TEXTURE_2D, depthbuffer);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, width, height, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    const float borderColor[] = {1.f, 1.f, 1.f, 1.f};
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthbuffer, 0);

    GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    if (GL_FRAMEBUFFER_COMPLETE != status)
        debug.error("[CreateDepthbuffer] Depthbuffer not complete. Status: %i", status);

    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
}
} // namespace
#pragma endregion

#pragma region SETUP
void Postprocessing::Init() {

    FromFile(ResourcesPath(JSON_PATH).c_str());

    InitBuffers();
    InitShaders();

    Mesh2D quadMesh = Mesh2D::Quad({}, 2, 2); // NDC QUAD
    // quadMesh.indices.clear();
    quadMesh.boneIndices.clear();
    quadMesh.boneWeights.clear();
    quadMesh.colors.clear();
    _quad.Init(quadMesh);
}

void Postprocessing::Free() {
    FreeBuffers();

    FreeShaders();
    _quad.Free();

    ToFile(ResourcesPath(JSON_PATH).c_str());
}

void Postprocessing::InitBuffers() {
    const ivec2 size = window.GetSize();
    debug.info("[Postprocessing::InitBuffers]={%i,%i}", size.x, size.y);

    CreateFramebuffer(_framebuffer, _textureHdr, GL_RGB16F, GL_FLOAT, size.x, size.y);
    CreateDepthbuffer(_depthbuffer, size.x, size.y);
    for (int i = 0; i < AUXILIAR_BUFFER_COUNT; ++i)
        CreateFramebuffer(_auxFrameBuffers[i], _auxTextures[i], GL_RGB, GL_UNSIGNED_BYTE, size.x, size.y);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}
void Postprocessing::FreeBuffers() {
    glDeleteFramebuffers(1, &_framebuffer);
    _framebuffer = 0;
    glDeleteTextures(1, &_textureHdr);
    _textureHdr = 0;
    glDeleteTextures(1, &_depthbuffer);
    _depthbuffer = 0;
    glDeleteFramebuffers(AUXILIAR_BUFFER_COUNT, _auxFrameBuffers);
    std::memset(_auxFrameBuffers, 0, sizeof(_auxFrameBuffers));
    glDeleteTextures(AUXILIAR_BUFFER_COUNT, _auxTextures);
    std::memset(_auxTextures, 0, sizeof(_auxTextures));
}
void Postprocessing::ResizeBuffers(int width, int height) {
    glBindTexture(GL_TEXTURE_2D, _textureHdr);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, width, height, 0, GL_RGB, GL_FLOAT, NULL);
    for (int i = 0; i < AUXILIAR_BUFFER_COUNT; ++i) {
        glBindTexture(GL_TEXTURE_2D, _auxTextures[i]);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
    }
    glBindTexture(GL_TEXTURE_2D, _depthbuffer);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, width, height, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
}

void Postprocessing::InitShaders() {
    Shader shaders[2];
    shaders[0].Compile(ResourcesPath("shaders/glsl330/screen_texture.vs").c_str(), GL_VERTEX_SHADER);
    // BASIC
    {
        shaders[1].Compile(ResourcesPath("shaders/glsl330/basic_texture.fs").c_str(), GL_FRAGMENT_SHADER);
        _basic.program.Compile(shaders, 2);
        shaders[1].Free();
        _basic.program.Use();
        SetUniform(_basic.program.GetUniformLocation("texture"), 0);
        assert(_basic.program.Validate());
    }
    // SOBEL
    {
        shaders[1].Compile(ResourcesPath("shaders/glsl330/sobel.fs").c_str(), GL_FRAGMENT_SHADER);
        _sobel.program.Compile(shaders, 2);
        shaders[1].Free();
        _sobel.farLoc = _sobel.program.GetUniformLocation("far");
        _sobel.nearLoc = _sobel.program.GetUniformLocation("near");
        _sobel.program.Use();
        SetUniform(_sobel.program.GetUniformLocation("depth_texture"), 0);
        assert(_sobel.program.Validate());
    }
    // DEPTH
    {
        shaders[1].Compile(ResourcesPath("shaders/glsl330/depth_color.fs").c_str(), GL_FRAGMENT_SHADER);
        _depth.program.Compile(shaders, 2);
        shaders[1].Free();
        _depth.farLoc = _depth.program.GetUniformLocation("far");
        _depth.nearLoc = _depth.program.GetUniformLocation("near");
        _depth.program.Use();
        SetUniform(_depth.program.GetUniformLocation("depth_texture"), 0);
        assert(_depth.program.Validate());
    }
    // BLUR
    {
        shaders[1].Compile(ResourcesPath("shaders/glsl330/blur.fs").c_str(), GL_FRAGMENT_SHADER);
        _blur.program.Compile(shaders, 2);
        shaders[1].Free();
        _blur.radiusLoc = _blur.program.GetUniformLocation("radius");
        _blur.program.Use();
        SetUniform(_blur.program.GetUniformLocation("color_texture"), 0);
        SetUniform(_blur.radiusLoc, _config.blurRadius);
        assert(_blur.program.Validate());
    }
    // GAUSSIAN BLUR
    {
        shaders[1].Compile(ResourcesPath("shaders/glsl330/gaussian_blur.fs").c_str(), GL_FRAGMENT_SHADER);
        _gaussianBlur.program.Compile(shaders, 2);
        shaders[1].Free();
        _gaussianBlur.directionLoc = _gaussianBlur.program.GetUniformLocation("direction");
        _gaussianBlur.program.Use();
        SetUniform(_gaussianBlur.program.GetUniformLocation("color_texture"), 0);
        SetGaussianBlurRadiusUniforms(_config.blurRadius, _config.gaussianDeviation);
        assert(_gaussianBlur.program.Validate());
    }
    // HDR
    {
        shaders[1].Compile(ResourcesPath("shaders/glsl330/hdr.fs").c_str(), GL_FRAGMENT_SHADER);
        _hdr.program.Compile(shaders, 2);
        shaders[1].Free();
        _hdr.thresholdLoc = _hdr.program.GetUniformLocation("threshold");
        _hdr.program.Use();
        SetUniform(_hdr.program.GetUniformLocation("hdr_texture"), 0);
        SetHdrThresholdUniform(_config.hdrThreshold);
        assert(_hdr.program.Validate());
    }
    // ANTIALIASING
    {
        shaders[1].Compile(ResourcesPath("shaders/glsl330/antialiasing.fs").c_str(), GL_FRAGMENT_SHADER);
        _antialiasing.program.Compile(shaders, 2);
        shaders[1].Free();
        _antialiasing.program.Use();
        SetUniform(_antialiasing.program.GetUniformLocation("color_texture"), 0);
        SetUniform(_antialiasing.program.GetUniformLocation("edges_texture"), 1);
        assert(_antialiasing.program.Validate());
    }
    // BLOOM
    {
        shaders[1].Compile(ResourcesPath("shaders/glsl330/bloom.fs").c_str(), GL_FRAGMENT_SHADER);
        _bloom.program.Compile(shaders, 2);
        shaders[1].Free();
        _bloom.exposureLoc = _bloom.program.GetUniformLocation("exposure");
        _bloom.program.Use();
        SetUniform(_bloom.program.GetUniformLocation("color_texture"), 0);
        SetUniform(_bloom.program.GetUniformLocation("blur_texture"), 1);
        SetUniform(_bloom.exposureLoc, _config.exposure);
        assert(_bloom.program.Validate());
    }
    shaders[0].Free();
}
void Postprocessing::FreeShaders() {
    _sobel.program.Free();
    _depth.program.Free();
    _blur.program.Free();
    _gaussianBlur.program.Free();
    _antialiasing.program.Free();
    _hdr.program.Free();
    _basic.program.Free();
    _bloom.program.Free();
}
#pragma endregion

#pragma region DEBUG DRAW

#if DEBUG_MODE
bool Postprocessing::DEBUG_Draw() {
    // if (keyboard.Mod(GLFW_MOD_CONTROL)) {
    //     if (keyboard.Triggered(GLFW_KEY_LEFT)) {
    //         DEBUG_drawPass = DebugPass(((uint32_t)DEBUG_drawPass - 1) % (uint32_t)DebugPass::COUNT);
    //         DEBUG_drawPass = (DebugPass)glm::clamp((int)DEBUG_drawPass, (int)DebugPass::NONE, (int)DebugPass::COUNT - 1);
    //         debug.info("Selected DebugPass:%s", debugPassNames[(int)DEBUG_drawPass]);
    //     }
    //     if (keyboard.Triggered(GLFW_KEY_RIGHT)) {
    //         DEBUG_drawPass = DebugPass(((uint32_t)DEBUG_drawPass + 1) % (uint32_t)DebugPass::COUNT);
    //         DEBUG_drawPass = (DebugPass)glm::clamp((int)DEBUG_drawPass, (int)DebugPass::NONE, (int)DebugPass::COUNT - 1);
    //         debug.info("Selected DebugPass:%s", debugPassNames[(int)DEBUG_drawPass]);
    //     }
    //     const Type allFlags = Type(Type::ANTIALIASING | Type::BLOOM);
    //     for (int i = 1; i < 9; ++i) {
    //         Type type = Type(1 << (i - 1));
    //         if (type > allFlags)
    //             break;
    //         unsigned key = GLFW_KEY_0 + i;
    //         if (keyboard.Triggered(key)) {
    //             _flags = Type(_flags ^ type);
    //             debug.info("Postprocessing flag: %i, set flag: %i", _flags, type);
    //             break;
    //         }
    //     }
    // }
    switch (DEBUG_drawPass) {
    case DebugPass::DEPTH:
        DepthPass(_auxFrameBuffers[_currentAuxFramebufferIdx], _depthbuffer);
        SelectNextAuxFramebuffer();
        break;
    case DebugPass::SOBEL:
        SobelPass(_auxFrameBuffers[_currentAuxFramebufferIdx], _depthbuffer);
        SelectNextAuxFramebuffer();
        break;
    case DebugPass::BLUR:
        BlurPass(_auxFrameBuffers[_currentAuxFramebufferIdx], _textureHdr);
        SelectNextAuxFramebuffer();
        break;
    case DebugPass::GAUSS_BLUR_H:
        GaussianBlurHorizontalPass(_auxFrameBuffers[_currentAuxFramebufferIdx], _textureHdr);
        SelectNextAuxFramebuffer();
        break;
    case DebugPass::GAUSS_BLUR_V:
        GaussianBlurVerticalPass(_auxFrameBuffers[_currentAuxFramebufferIdx], _textureHdr);
        SelectNextAuxFramebuffer();
        break;
    case DebugPass::GAUSS_BLUR:
        GaussianBlurPassLoop();
        break;
    case DebugPass::HDR:
        HdrPass(_auxFrameBuffers[_currentAuxFramebufferIdx], _textureHdr);
        SelectNextAuxFramebuffer();
        break;
    default:
        break;
    }

    return DebugPass::NONE != DEBUG_drawPass;
}
#endif

#pragma endregion

#pragma region DRAW

void Postprocessing::Draw() {
#if HOT_RELOAD
    if (keyboard.Mod(GLFW_MOD_CONTROL) && keyboard.Triggered(GLFW_KEY_R)) {
        debug.info("[Postprocessing] HOT RELOAD");
        Free();
        Init();
    }
#endif
    GLuint outputTexture = _textureHdr; // hack para dibujar la textura correcta
    GLuint outputFramebuffer = _framebuffer;
    glDisable(GL_DEPTH_TEST);
    _quad.Bind();
#if DEBUG_MODE
    if (DEBUG_Draw()) {
        outputTexture = _auxTextures[_prevAuxFramebufferIdx];
        outputFramebuffer = _auxFrameBuffers[_prevAuxFramebufferIdx];
    } else
#endif
    {
        // Post-processing types
        if (HasFlag(ANTIALIASING))
            DrawAntialiasing();
        if (HasFlag(BLOOM))
            DrawBloom();
        if (0 != _flags) {
            outputTexture = _auxTextures[_prevAuxFramebufferIdx];
            outputFramebuffer = _auxFrameBuffers[_prevAuxFramebufferIdx];
        }
    }

    // BlitFramebuffers(_depthbuffer, 0, window.GetWidth(), window.GetHeight(), GL_DEPTH_BUFFER_BIT, GL_NEAREST);
    // draw final result
    // glBindFramebuffer(GL_FRAMEBUFFER, 0);
    // _basic.program.Use();
    // glActiveTexture(GL_TEXTURE0);
    // glBindTexture(GL_TEXTURE_2D, outputTexture);
    // _quad.Draw();
    // glEnable(GL_DEPTH_TEST);

    // glBindFramebuffer(GL_READ_FRAMEBUFFER, outputFramebuffer);   // already bound
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
    glBlitFramebuffer(0, 0, window.GetWidth(), window.GetHeight(), 0, 0,
                      window.GetWidth(), window.GetHeight(),
                      GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT, GL_NEAREST);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);

    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
    // BlitFramebuffers(_framebuffer, 0, window.GetWidth(), window.GetHeight(), GL_DEPTH_BUFFER_BIT);
}

void Postprocessing::DrawAntialiasing() {

    // SOBEL PASS
    SobelPass(_auxFrameBuffers[_currentAuxFramebufferIdx], _depthbuffer);
    SelectNextAuxFramebuffer();
    // ANTIALIASING PASS
    AntialiasingPass(_auxFrameBuffers[_currentAuxFramebufferIdx], _textureHdr, _auxTextures[_prevAuxFramebufferIdx]);
    SelectNextAuxFramebuffer();
}

void Postprocessing::DrawBloom() {
    // HDR PASS
    HdrPass(_auxFrameBuffers[_currentAuxFramebufferIdx], _textureHdr);
    SelectNextAuxFramebuffer();

    // BLUR PASS
    GaussianBlurPassLoop();

    // BLOOM PASS
    BloomPass(_auxFrameBuffers[_currentAuxFramebufferIdx], _textureHdr, _auxTextures[_prevAuxFramebufferIdx]);
    SelectNextAuxFramebuffer();
}

#pragma endregion

#pragma region DRAW PASSES

void Postprocessing::DepthPass(const GLuint drawFbo, const GLuint depthTextureId) const {
    _depth.program.Use();
    glBindFramebuffer(GL_FRAMEBUFFER, drawFbo);
    glClear(GL_COLOR_BUFFER_BIT);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, depthTextureId);
    _quad.Draw();
}
void Postprocessing::SobelPass(const GLuint drawFbo, const GLuint depthTextureId) const {
    _sobel.program.Use();
    glBindFramebuffer(GL_FRAMEBUFFER, drawFbo);
    glClear(GL_COLOR_BUFFER_BIT);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, depthTextureId);
    _quad.Draw();
}
void Postprocessing::AntialiasingPass(const GLuint drawFbo, const GLuint colorTextureId, const GLuint edgesTextureId) const {
    _antialiasing.program.Use();
    glBindFramebuffer(GL_FRAMEBUFFER, drawFbo);
    glClear(GL_COLOR_BUFFER_BIT);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, colorTextureId);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, edgesTextureId);
    _quad.Draw();
}
void Postprocessing::HdrPass(const GLuint drawFbo, const GLuint hdrTextureId) const {
    _hdr.program.Use();
    glBindFramebuffer(GL_FRAMEBUFFER, drawFbo);
    glClear(GL_COLOR_BUFFER_BIT);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, hdrTextureId);
    _quad.Draw();
}
void Postprocessing::BlurPass(const GLuint drawFbo, const GLuint colorTextureId) const {
    _blur.program.Use();
    glBindFramebuffer(GL_FRAMEBUFFER, drawFbo);
    glClear(GL_COLOR_BUFFER_BIT);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, colorTextureId);
    SetUniform(_blur.radiusLoc, _config.blurRadius);
    _quad.Draw();
}
void Postprocessing::GaussianBlurPassLoop() {
    const int blurPasses = _config.gaussBlurPassCount * 2;
    const vec2 directions[2] = {{1, 0}, {0, 1}};
    for (int i = 0; i < blurPasses; ++i) {
        const int currentIdx = i % 2;
        GaussianBlurPass(_auxFrameBuffers[_currentAuxFramebufferIdx], _auxTextures[_prevAuxFramebufferIdx], directions[currentIdx]);
        SelectNextAuxFramebuffer();
    }
}
void Postprocessing::GaussianBlurPass(const GLuint drawFbo, const GLuint colorTextureId, const vec2 &direction) const {
    assert(direction.x == 1 || direction.y == 1);
    assert(glm::epsilonEqual(glm::length2(direction), 1.0f, glm::epsilon<float>()));
    _gaussianBlur.program.Use();
    glBindFramebuffer(GL_FRAMEBUFFER, drawFbo);
    glClear(GL_COLOR_BUFFER_BIT);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, colorTextureId);
    SetUniform(_gaussianBlur.directionLoc, direction);
    _quad.Draw();
}
void Postprocessing::BloomPass(const GLuint drawFbo, const GLuint colorTextureId, const GLuint blurTextureId) const {
    // glBlendFunc(GL_ONE, GL_ONE);
    _bloom.program.Use();
    glBindFramebuffer(GL_FRAMEBUFFER, drawFbo);
    glClear(GL_COLOR_BUFFER_BIT);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, colorTextureId);
    // _quad.Draw();
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, blurTextureId);
    _quad.Draw();
    // glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}
#pragma endregion

#pragma region CONFIG
void Postprocessing::StartFrameBuffer() const {
    glBindFramebuffer(GL_FRAMEBUFFER, _framebuffer);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Postprocessing::UnbindFrameBuffer() {
    glBindFramebuffer(GL_FRAMEBUFFER, 0); // Default framebuffer
}

void Postprocessing::SetFlag(Type flag, bool value) {
    uint16_t invMask = ~(1 << flag);
    _flags &= invMask;
    _flags |= (uint16_t(value) & 1) << flag;
}

bool Postprocessing::HasFlag(Type flag) const {
    return (_flags & (1 << flag)) != 0;
}

void Postprocessing::SetCameraFarUniforms(float far) const {
    _sobel.program.Use();
    SetUniform(_sobel.farLoc, far);
    _depth.program.Use();
    SetUniform(_depth.farLoc, far);
    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
}

void Postprocessing::SetCameraNearUniforms(float near) const {
    _sobel.program.Use();
    SetUniform(_sobel.nearLoc, near);
    _depth.program.Use();
    SetUniform(_depth.nearLoc, near);
    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
}
void Postprocessing::SetHdrThresholdUniform(float hdrThreshold) const {
    _hdr.program.Use();
    SetUniform(_hdr.thresholdLoc, hdrThreshold);
    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
}
void Postprocessing::SetExposureUniform(float exposure) const {
    _bloom.program.Use();
    SetUniform(_bloom.exposureLoc, exposure);
    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
}

void Postprocessing::SetBlurRadiusUniform(int radius) const {
    _blur.program.Use();
    SetUniform(_blur.radiusLoc, radius);
    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
}

void Postprocessing::SetGaussianBlurRadiusUniforms(int radius, float deviation) const {
    if (deviation <= 0) {
        debug.warning("[Postprocessing::SetGaussianBlurRadius] Deviation <= 0");
        return;
    }
    std::vector<float> distribution = Math::GaussianDistribution(radius, deviation);
    _gaussianBlur.program.Use();
    int kernelSizeLoc = _gaussianBlur.program.GetUniformLocation("kernelSize");
    SetUniform(kernelSizeLoc, radius);
    for (int i = 0; i < radius; ++i) {
        int kernelLoc = _gaussianBlur.program.GetUniformLocation(TextFormat("kernel[%i]", i));
        SetUniform(kernelLoc, distribution[i]);
    }
    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
}

#pragma endregion

#pragma region JSON
Json::Value Postprocessing::Config::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(flagStates)] = JsonUtility::ToJson(flagStates);
    jsonObject[VAR_NAME(blurRadius)] = JsonUtility::ToJson(blurRadius);
    jsonObject[VAR_NAME(hdrThreshold)] = JsonUtility::ToJson(hdrThreshold);
    jsonObject[VAR_NAME(exposure)] = JsonUtility::ToJson(exposure);
    jsonObject[VAR_NAME(gaussianDeviation)] = JsonUtility::ToJson(gaussianDeviation);
    jsonObject[VAR_NAME(gaussBlurPassCount)] = JsonUtility::ToJson(gaussBlurPassCount);
    return jsonObject;
}
void Postprocessing::Config::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(flagStates)], flagStates);
    JsonUtility::FromJson(jsonObject[VAR_NAME(blurRadius)], blurRadius);
    JsonUtility::FromJson(jsonObject[VAR_NAME(hdrThreshold)], hdrThreshold);
    JsonUtility::FromJson(jsonObject[VAR_NAME(exposure)], exposure);
    JsonUtility::FromJson(jsonObject[VAR_NAME(gaussianDeviation)], gaussianDeviation);
    JsonUtility::FromJson(jsonObject[VAR_NAME(gaussBlurPassCount)], gaussBlurPassCount);
}

Json::Value Postprocessing::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(_config)] = JsonUtility::ToJson(_config);

    JsonUtility::AddEnumNamesToIndexAsComments(jsonObject[VAR_NAME(_config)][VAR_NAME(flagStates)], typeNames);

    return jsonObject;
}
void Postprocessing::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(_config)], _config);

    for (int i = 0; i < _config.flagStates.size(); ++i)
        SetFlag((Type)i, _config.flagStates[i]);
}
bool Postprocessing::ToFile(const char *path) const {
    Json::Value jsonObject = ToJson();
    return JsonUtility::ToFile(path, jsonObject);
}
bool Postprocessing::FromFile(const char *path) {
    Json::Value jsonObject = JsonUtility::FromFile(path);
    if (jsonObject.isNull())
        return false;
    FromJson(jsonObject);
    return true;
}
#pragma endregion

#pragma region EDITOR
#if DEBUG_MODE
void Postprocessing::Edit() {
    IMGUI_UTILITY_EDIT_JSON("Json")

    static int comboSelection = (int)DEBUG_drawPass;
    if (ImGui::Combo("DEBUG Draw", &comboSelection, debugPassNames, sizeof(debugPassNames) / sizeof(const char *))) {
        DEBUG_drawPass = (DebugPass)comboSelection;
    }
    if (ImGui::Button("Update Shader Uniforms")) {
        SetHdrThresholdUniform(_config.hdrThreshold);
        SetExposureUniform(_config.exposure);
        SetBlurRadiusUniform(_config.blurRadius);
        SetGaussianBlurRadiusUniforms(_config.blurRadius, _config.gaussianDeviation);
        debug.info("[Postprocessing::EditorGui] Updated config uniforms");
    }
}
#endif
#pragma endregion
} // namespace Engine