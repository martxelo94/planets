#ifndef PRIMITIVE_HPP
#define PRIMITIVE_HPP

#include "math/types.hpp"
#include "mesh_buffer.hpp"
#include "shader_program.hpp"
#include "color.hpp"

namespace Engine {

struct ShaderProgram;
struct Mesh3D;
struct Camera3D;
struct TextureBuffer;

class Primitive {
public:
    enum Type { NONE = -1,
                QUAD,
                CUBE,
                SPHERE,
                COUNT };

private:
    MeshBuffer _quad3D;
    MeshBuffer _quad2D;
    MeshBuffer _cube;
    MeshBuffer _sphereSimple;
    MeshBuffer _circle3D;
    MeshBuffer _circle2D;

    mat4 _vp; // view projection matrix
    uint32_t _glDrawMode = GL_TRIANGLES;

    struct {
        ShaderProgram program;
        int transformLoc;
        int colorLoc;
        unsigned int vao, vbo; // dynamic buffers for point/line drawing
    } _shader2D, _shader3D;

    struct {
        ShaderProgram program;
        int transformLoc;
        int textureLoc;
    } _shaderTexture2D;

    struct {
        ShaderProgram program;
        unsigned int vao; // dummy vao
        int vpLoc;
        int cameraPosLoc;
        int gridSizeLoc;
        int cellSizeLoc;
        int colorThickLoc;
        int colorThinLoc;
        int minPixelsBetweenCellsLoc;
        int alphaThresholdLoc;
    } _gridShader;

public:
    void Init();
    void Free();

    inline uint32_t GetDrawMode() const { return _glDrawMode; }

    inline void SetViewProjection(const mat4 &vp) { _vp = vp; }
    inline void SetDrawMode(uint32_t glDrawMode) { _glDrawMode = glDrawMode; }
    // void SetShaderProgram(const ShaderProgram &sh);

    // World
    void DrawMesh(const MeshBuffer &mb, const vec3 &pos, const vec3 &scale, const vec3 &rotation, Color32 color = Color32::white);
    void DrawPoint(const vec3 &point, float size = 1.0f, Color32 color = Color32::white);
    void DrawPoints(const std::vector<vec3> &points, float size = 1.0f, Color32 color = Color32::white);
    void DrawLine(const std::vector<vec3> &linePoints, float lineWidth = 1.0f, Color32 color = Color32::white);
    void DrawQuad(const vec3 &pos, const vec3 &scale, const vec3 &faceDirection, Color32 color = Color32::white, bool drawBackFace = true);
    void DrawCircle(const vec3 &pos, float radius, const vec3 &faceDirection, Color32 color = Color32::white);
    void DrawCube(const vec3 &pos, const vec3 &scale, const vec3 &rotationRadianAngles, Color32 color = Color32::white);
    void DrawSphere(const vec3 &pos, float radius, Color32 color = Color32::white);
    void DrawGrid(const vec3 &cameraPos, float cellSize, float gridSize, Color32 colorThick = Color32::black, Color32 colorThin = Color32::grey);
    // Screen space
    void DrawPoint(const vec2 &, float size = 1.0f, Color32 color = Color32::white);
    void DrawPoints(const std::vector<vec2> &, float size = 1.0f, Color32 color = Color32::white);
    void DrawLine(const std::vector<vec2> &linePoints, float lineWidth = 1.0f, Color32 color = Color32::white);
    void DrawQuad(const vec2 &pos, const vec2 &scale, float rotation, Color32 color = Color32::white);
    void DrawQuad(const vec2 &pos, const vec2 &scale, float rotation, const TextureBuffer &texture);
    void DrawCircle(const vec2 &pos, float radius, Color32 color = Color32::white);
    void DrawWorldAxis(const mat3 &cameraView, const vec2 &screenPos, float axisLengthSreen = 10.0f, float axisWidthScreen = 1.0f) const;
};
extern Primitive primitive;
} // namespace Engine

#endif