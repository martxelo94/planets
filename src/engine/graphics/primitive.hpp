#ifndef PRIMITIVE_HPP
#define PRIMITIVE_HPP

#include "engine/math/types.hpp"
#include "engine/math/plane.hpp"
#include "mesh_buffer.hpp"
#include "shader_program.hpp"
#include "color.hpp"
#include <vector>

namespace Engine {

struct ShaderProgram;
struct Mesh;

class Primitive {
public:
    enum Type { NONE = -1,
                QUAD,
                CUBE,
                SPHERE,
                COUNT };

private:
    MeshBuffer _quad;
    MeshBuffer _cube;
    MeshBuffer _sphere;

    mat4 _vp; // view projection matrix
    ShaderProgram _sh2D;
    ShaderProgram _sh3D;
    int _shader2DLocs[1];
    int _shader3DLocs[2];

public:
    void Init();
    void Free();

    void SetViewProjection(const mat4 &vp);
    // void SetShaderProgram(const ShaderProgram &sh);

    // World space
    void DrawPoint(const vec3 &point, Color32 color = Color32::white);
    void DrawPoints(const std::vector<vec3> &points, Color32 color = Color32::white);
    void DrawQuad(const vec3 &pos, const vec3 &scale, const vec3 &faceDirection, Color32 color = Color32::white);
    void DrawCube(const vec3 &pos, const vec3 &scale, const vec3 &rotationRadianAngles, Color32 color = Color32::white);
    void DrawSphere(const vec3 &pos, float radius, Color32 color = Color32::white);
    void DrawLine(const std::vector<vec3> &linePoints, Color32 color = Color32::white);
    void DrawGrid(const ivec2 &cells, float separation, Math::Plane plane = {}, Color32 color = Color32::white);
    
    // Screen space
    void DrawLine(const std::vector<vec2> &linePoints, Color32 color = Color32::white);
void DrawCircle(const vec2& pos, float radius, Color32 color = Color32::white);
    static Mesh CreateQuad();
    static Mesh CreateCube();
    static Mesh CreateSphere(uint16_t rings, uint16_t slices);
};
extern Primitive primitive;
} // namespace Engine

#endif