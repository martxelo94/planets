#include <glad/gl.h>
#include "primitive.hpp"
#include "engine/defines.hpp"
#include "engine/math/plane.hpp"
#include "engine/math/types.hpp"
#include "mesh_2d.hpp"
#include "mesh_3d.hpp"
#include "shader.hpp"
#include "types.hpp"
#include "utility.hpp"
#include "engine/core/window.hpp"
#include "engine/core/debug.hpp"

#define LOC_COLOR 0
#define LOC_MVP   1

namespace Engine {

Primitive primitive;

void Primitive::Init() {
    Shader shaders[2];
    shaders[0].Compile(ResourcesPath("shaders/glsl330/primitive_2d.vs").c_str(), GL_VERTEX_SHADER);
    shaders[1].Compile(ResourcesPath("shaders/glsl330/primitive.fs").c_str(), GL_FRAGMENT_SHADER);
    _shader2D.program.Compile(shaders, 2);
    shaders[0].Free();
    shaders[0].Compile(ResourcesPath("shaders/glsl330/primitive_3d.vs").c_str(), GL_VERTEX_SHADER);
    _shader3D.program.Compile(shaders, 2);
    shaders[0].Free();
    shaders[1].Free();

    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);

    _shader2D.colorLoc = _shader2D.program.GetUniformLocation(UNIFORM_COLOR);
    _shader2D.transformLoc = _shader3D.program.GetUniformLocation(UNIFORM_TRANSFORM);
    _shader3D.colorLoc = _shader3D.program.GetUniformLocation(UNIFORM_COLOR);
    _shader3D.transformLoc = _shader3D.program.GetUniformLocation(UNIFORM_TRANSFORM);

    _quad3D = Mesh3D::Quad({}, 1.0f, 1.0f);
    _quad2D = Mesh2D::Quad({}, 1, 1);
    _cube = Mesh3D::Cube({}, {1, 1, 1});
    _sphere = Mesh3D::Sphere({}, 1.0f, 16, 20);
    _circle = Mesh2D::Circle({}, 1, 32);
}
void Primitive::Free() {
    _shader2D.program.Free();
    _shader3D.program.Free();

    _quad3D.Free();
    _quad2D.Free();
    _cube.Free();
    _sphere.Free();
    _circle.Free();
}

// void Primitive::SetViewProjection(const mat4 &vp) { _vp = vp; }
// void Primitive::SetShaderProgram(const ShaderProgram &sh) {
//     _sh = &sh;
//     _shaderLocs[LOC_MVP] = sh.GetUniformLocation(UNIFORM_MVP);
//     _shaderLocs[LOC_COLOR] = sh.GetUniformLocation(UNIFORM_COLOR);
// }

void Primitive::DrawPoint(const vec3 &point, Color32 color) {
    // TODO: implement me
}

void Primitive::DrawPoints(const std::vector<vec3> &points, Color32 color) {
    // TODO: implement me
}

void Primitive::DrawQuad(const vec3 &pos, const vec3 &scale,
                         const vec3 &faceDirection, Color32 color) {
    mat4 mvp = _vp * glm::translate(pos) * glm::scale(scale) *
               glm::lookAt(faceDirection, {}, {0, 1, 0});
    _shader3D.program.Use();
    SetUniform(_shader3D.transformLoc, mvp);
    color.SetUniformRGBA(_shader3D.colorLoc);
    _quad3D.Bind();
    _quad3D.Draw();
}

void Primitive::DrawCube(const vec3 &pos, const vec3 &scale,
                         const vec3 &rotationRadianAngles, Color32 color) {
    mat4 mvp = _vp * glm::translate(pos) * glm::scale(scale) *
               mat4(quat(rotationRadianAngles));
    _shader3D.program.Use();
    SetUniform(_shader3D.transformLoc, mvp);
    color.SetUniformRGBA(_shader3D.colorLoc);
    _cube.Bind();
    _cube.Draw();
}

void Primitive::DrawSphere(const vec3 &pos, float radius, Color32 color) {
    mat4 mvp = _vp * glm::translate(pos) * glm::scale(vec3{radius});
    _shader3D.program.Use();
    SetUniform(_shader3D.transformLoc, mvp);
    color.SetUniformRGBA(_shader3D.colorLoc);
    _sphere.Bind();
    _sphere.Draw();
}

namespace {
template <typename T>
void CreateLineBuffers(const std::vector<T> &linePoints, GLuint &vao, GLuint &vbo) {
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(T) * linePoints.size(),
                 linePoints.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, T::length(), GL_FLOAT, GL_FALSE, 0, 0);
}
} // namespace

void Primitive::DrawLine(const std::vector<vec3> &linePoints, Color32 color) {
    if (linePoints.empty())
        return;

    GLuint vao, vbo;
    CreateLineBuffers(linePoints, vao, vbo);

    _shader3D.program.Use();
    SetUniform(_shader3D.transformLoc, _vp);
    color.SetUniformRGBA(_shader3D.colorLoc);
    glDrawArrays(GL_LINES, 0, (GLsizei)linePoints.size());

    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
}
void Primitive::DrawLine(const std::vector<vec2> &linePoints, Color32 color) {
    if (linePoints.empty())
        return;

    GLuint vao, vbo;
    CreateLineBuffers(linePoints, vao, vbo);

    _shader2D.program.Use();
    const mat4 transform = window.Projection();
    SetUniform(_shader2D.transformLoc, transform);
    // glUniformMatrix4fv(_shaderLocs[LOC_MVP], 1, GL_FALSE, &(_vp[0][0]));
    color.SetUniformRGBA(_shader2D.colorLoc);
    glDrawArrays(GL_LINES, 0, (GLsizei)linePoints.size());

    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
}
void Primitive::DrawGrid(const ivec2 &cells, float separation,
                         Math::Plane plane, Color32 color) {
    // TODO: implement me
}
void Primitive::DrawCircle(const vec2 &pos, float radius, Color32 color) {
    
    _shader2D.program.Use();
    const mat4 transform = window.Projection() * glm::translate(vec3{pos, 0.0f}) * glm::scale(vec3{radius, radius, 1.0f});
    SetUniform(_shader2D.transformLoc, transform);
    color.SetUniformRGBA(_shader2D.colorLoc);
    _circle.Bind();
    _circle.Draw();
}
} // namespace Engine